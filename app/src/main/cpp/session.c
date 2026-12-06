/*
 * "session": resumes TLS sessions from one API connection to the next.
 *
 * curl 7.52.1 keeps its TLS sessions in each request ("easy" handle), and the game creates a
 * new one per request: a new HTTPS connection therefore always redoes the full handshake
 * (two round trips, certificate check). With the "connection" module, these new
 * connections are rare (launch, pause longer than the server's timeout, server restarted),
 * but each one still pays for that handshake.
 *
 * The module hooks SSL_connect (OpenSSL 1.1.0c, exported by libgame.so). Before the first
 * call of a connection (key: requested TLS name and peer address):
 *  - it reopens TLS tickets (RFC 5077), which curl disables (SSL_OP_NO_TICKET) because it resumes
 *    its sessions by their id; but Go's TLS server (Caddy, for example) does not keep
 *    sessions by id and only resumes by ticket;
 *  - if a session is kept for the same key, it hands it over
 *    (SSL_set_session): the server resumes it and the handshake takes one round trip, or it
 *    rejects it and the full handshake happens as before.
 * After a successful handshake, the session (with its ticket) is kept for the next one; after a
 * failure, it is forgotten.
 *
 * Sessions stay in memory, never on disk: they carry the session secret.
 * They disappear with the process; an expired session is not offered.
 *
 * Study: docs/notes/connexion-persistante-etude.md in the server repository (batch P4).
 */
#include <arpa/inet.h>
#include <dlfcn.h>
#include <jni.h>
#include <netinet/in.h>
#include <pthread.h>
#include <stdio.h>
#include <string.h>
#include <sys/socket.h>
#include <time.h>

#include "bfmod.h"
#include "shadowhook.h"

#define NUM_SESSIONS 8
#define SSL_OP_NO_TICKET 0x00004000UL

static int (*p_connect)(void *);
static void *(*p_get_session)(const void *);
static int (*p_set_session)(void *, void *);
static void *(*p_get1_session)(void *);
static void (*p_free)(void *);
static int (*p_get_fd)(const void *);
static int (*p_reused)(const void *);
static long (*p_session_time)(const void *);
static long (*p_session_timeout)(const void *);
static const char *(*p_name)(const void *, int);
static int (*p_error)(const void *, int);
static unsigned long (*p_clear_options)(void *, unsigned long);
static int (*p_has_ticket)(const void *);

struct entry {
    char key[320];  /* "name|ip:port": SNI (empty for an IP address) and peer */
    void *session;  /* SSL_SESSION, a reference owned by us */
};

static struct entry g_sessions[NUM_SESSIONS];
static int g_next; /* entry replaced when all are taken */
static pthread_mutex_t g_lock = PTHREAD_MUTEX_INITIALIZER;
static int g_told;
static char g_reason[96];

/* The connection key: "name|ip:port", the requested TLS name (SNI, set by curl before
 * SSL_connect; empty for an IP address) and the peer. Two names served by the same ip:port do not
 * share their sessions: curl checks the name against the certificate kept in the session. */
static int peer_key(void *ssl, char *key, size_t n) {
    int fd = p_get_fd(ssl);
    struct sockaddr_storage a;
    socklen_t l = sizeof(a);
    if (fd < 0 || getpeername(fd, (struct sockaddr *)&a, &l) != 0) return 0;
    char host[INET6_ADDRSTRLEN];
    int port;
    if (a.ss_family == AF_INET) {
        const struct sockaddr_in *v4 = (const struct sockaddr_in *)&a;
        if (!inet_ntop(AF_INET, &v4->sin_addr, host, sizeof(host))) return 0;
        port = ntohs(v4->sin_port);
    } else if (a.ss_family == AF_INET6) {
        const struct sockaddr_in6 *v6 = (const struct sockaddr_in6 *)&a;
        if (!inet_ntop(AF_INET6, &v6->sin6_addr, host, sizeof(host))) return 0;
        port = ntohs(v6->sin6_port);
    } else {
        return 0;
    }
    const char *name = p_name(ssl, 0); /* TLSEXT_NAMETYPE_host_name */
    snprintf(key, n, "%s|%s:%d", name ? name : "", host, port);
    return 1;
}

static int expired(const void *session) {
    return (long)time(NULL) >= p_session_time(session) + p_session_timeout(session);
}

/* Gives ssl the session kept for key, if there is one still valid. */
static void offer(void *ssl, const char *key) {
    pthread_mutex_lock(&g_lock);
    for (int i = 0; i < NUM_SESSIONS; i++) {
        if (g_sessions[i].session && strcmp(g_sessions[i].key, key) == 0) {
            if (expired(g_sessions[i].session)) {
                p_free(g_sessions[i].session);
                g_sessions[i].session = NULL;
            } else {
                p_set_session(ssl, g_sessions[i].session); /* SSL_set_session takes its own reference */
            }
            break;
        }
    }
    pthread_mutex_unlock(&g_lock);
}

/* Forgets the session kept for key (failed handshake: it must not be offered again). */
static void forget(const char *key) {
    pthread_mutex_lock(&g_lock);
    for (int i = 0; i < NUM_SESSIONS; i++) {
        if (g_sessions[i].session && strcmp(g_sessions[i].key, key) == 0) {
            p_free(g_sessions[i].session);
            g_sessions[i].session = NULL;
        }
    }
    pthread_mutex_unlock(&g_lock);
}

/* Keeps the session of ssl for key (replaces the old one). */
static void keep(void *ssl, const char *key) {
    void *s = p_get1_session(ssl);
    if (!s) return;
    pthread_mutex_lock(&g_lock);
    int slot = -1;
    for (int i = 0; i < NUM_SESSIONS && slot < 0; i++) {
        if (g_sessions[i].session && strcmp(g_sessions[i].key, key) == 0) slot = i;
    }
    for (int i = 0; i < NUM_SESSIONS && slot < 0; i++) {
        if (!g_sessions[i].session) slot = i;
    }
    if (slot < 0) {
        slot = g_next;
        g_next = (g_next + 1) % NUM_SESSIONS;
    }
    if (g_sessions[slot].session) p_free(g_sessions[slot].session);
    g_sessions[slot].session = s;
    snprintf(g_sessions[slot].key, sizeof(g_sessions[slot].key), "%s", key);
    pthread_mutex_unlock(&g_lock);
}

static int connect_hook(void *ssl) {
    char key[320];
    int has_key = 0;
    if (p_get_session(ssl) == NULL) { /* first call for this connection */
        p_clear_options(ssl, SSL_OP_NO_TICKET);
        has_key = peer_key(ssl, key, sizeof(key));
        if (has_key) offer(ssl, key);
    }
    int r = p_connect(ssl);
    if (r <= 0) {
        int e = p_error(ssl, r);
        if (e != 2 && e != 3) { /* neither SSL_ERROR_WANT_READ nor SSL_ERROR_WANT_WRITE: handshake failed */
            if (!has_key) has_key = peer_key(ssl, key, sizeof(key));
            if (has_key) forget(key);
        }
    } else if (r == 1) {
        if (!has_key) has_key = peer_key(ssl, key, sizeof(key));
        if (has_key) {
            keep(ssl, key);
            if (g_told < 20) {
                g_told++;
                void *session = p_get_session(ssl);
                LOGI("session: %s TLS handshake with %s%s", p_reused(ssl) ? "abbreviated (session resumed)" : "full", key,
                     session && p_has_ticket(session) ? ", ticket received" : ", no ticket");
            }
        }
    }
    return r;
}

static const char *install(void) {
    if (!identify_game()) return "unexpected libgame.so";
    RESOLVE(p_get_session, "SSL_get_session");
    RESOLVE(p_set_session, "SSL_set_session");
    RESOLVE(p_get1_session, "SSL_get1_session");
    RESOLVE(p_free, "SSL_SESSION_free");
    RESOLVE(p_get_fd, "SSL_get_fd");
    RESOLVE(p_reused, "SSL_session_reused");
    RESOLVE(p_session_time, "SSL_SESSION_get_time");
    RESOLVE(p_session_timeout, "SSL_SESSION_get_timeout");
    RESOLVE(p_clear_options, "SSL_clear_options");
    RESOLVE(p_has_ticket, "SSL_SESSION_has_ticket");
    RESOLVE(p_name, "SSL_get_servername");
    RESOLVE(p_error, "SSL_get_error");
    void *connect_game = dlsym(g_game, "SSL_connect");
    if (!connect_game) return "symbol not found: SSL_connect";
    if (!shadowhook_hook_sym_addr(connect_game, (void *)connect_hook, (void **)&p_connect)) {
        snprintf(g_reason, sizeof(g_reason), "SSL_connect: %s", shadowhook_to_errmsg(shadowhook_get_errno()));
        return g_reason;
    }
    return NULL;
}

/* Mod.session(): null if in place, otherwise the reason (nothing is changed). */
JNIEXPORT jstring JNICALL Java_bfclient_mod_Mod_session(JNIEnv *env, jclass cls) {
    (void)cls;
    const char *error = install();
    return error ? (*env)->NewStringUTF(env, error) : NULL;
}
