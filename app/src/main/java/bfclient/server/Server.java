package bfclient.server;

import android.content.Context;
import android.content.SharedPreferences;
import java.io.ByteArrayInputStream;
import java.nio.charset.StandardCharsets;
import java.security.KeyStore;
import java.security.cert.Certificate;
import java.security.cert.CertificateFactory;
import java.util.Collection;
import java.util.Enumeration;
import java.util.Locale;
import java.util.regex.Matcher;
import java.util.regex.Pattern;
import javax.net.ssl.SSLContext;
import javax.net.ssl.SSLSocketFactory;
import javax.net.ssl.TrustManagerFactory;

/**
 * The server chosen by the player, kept in the "BFCLIENT" preferences (keys renamed from the names of
 * older builds by bfclient.update.Update, before this class reads them).
 */
public final class Server {

    static final String PREFERENCES = "BFCLIENT";
    private static final String ADDRESS = "server_address";
    private static final String HTTPS = "server_https";
    private static final String CA = "server_ca";
    private static final String FILES = "server_files";
    /** True: the old server's game data is to be erased at the next cold startup. */
    private static final String ERASE_PENDING = "erase_pending";

    /** host, IPv4 or [IPv6], then an optional port. */
    private static final Pattern PATTERN = Pattern.compile(
            "^(?:[a-z0-9](?:[a-z0-9-]{0,61}[a-z0-9])?(?:\\.[a-z0-9](?:[a-z0-9-]{0,61}[a-z0-9])?)*|\\[[0-9a-f:]+\\])(?::(\\d{1,5}))?$");

    private static String address;
    private static boolean https;
    private static String ca;
    private static String files;

    private Server() {
    }

    /** Reads the saved choice; called early, by the application. */
    public static synchronized void load(Context context) {
        SharedPreferences p = context.getSharedPreferences(PREFERENCES, 0);
        address = p.getString(ADDRESS, null);
        https = p.getBoolean(HTTPS, false);
        ca = p.getString(CA, null);
        files = p.getString(FILES, null);
    }

    static synchronized void save(Context context, String newAddress, boolean newHttps, String newCa,
                                         String newFiles) {
        context.getSharedPreferences(PREFERENCES, 0).edit()
                .putString(ADDRESS, newAddress)
                .putBoolean(HTTPS, newHttps)
                .putString(CA, newCa)
                .putString(FILES, newFiles)
                .commit();
        address = newAddress;
        https = newHttps;
        ca = newCa;
        files = newFiles;
    }

    /** Old server's data to erase before the next game launch (libgame.so not loaded). */
    static void setErasePending(Context context, boolean toErase) {
        context.getSharedPreferences(PREFERENCES, 0).edit().putBoolean(ERASE_PENDING, toErase).commit();
    }

    public static boolean isErasePending(Context context) {
        return context.getSharedPreferences(PREFERENCES, 0).getBoolean(ERASE_PENDING, false);
    }

    public static synchronized boolean isChosen() {
        return address != null;
    }

    public static synchronized String address() {
        return address;
    }

    public static synchronized boolean https() {
        return https;
    }

    public static synchronized String ca() {
        return ca;
    }

    /** The host entered for the files, or null. */
    static synchronized String enteredFiles() {
        return files;
    }

    /**
     * Game files, with their scheme: "https://host[:port]" or "http://host[:port]". The
     * scheme applies to all files (CommonUtils::getResourceUrl, cpp/bfmod.c), the host to the
     * re-download of the MST tables, when /dls does not announce one ("resource").
     * <ul>
     * <li>Nothing entered: the address itself over HTTPS, for an HTTPS server without a player CA
     * (public certificate). Otherwise as before: the address over HTTP, without its port if the API is over
     * HTTPS.</li>
     * <li>"https://…" entered: over HTTPS (rejected over HTTP or with a player CA, see
     * {@link #filesSetting}).</li>
     * <li>Host entered without a scheme, or "http://…": over HTTP.</li>
     * </ul>
     * The MST tables go through the game's Java (httpclientandroidlib), which only trusts
     * the system authorities: a player CA is not known there, hence HTTP with it.
     */
    public static synchronized String files() {
        if (address == null) {
            return null;
        }
        if (files == null) {
            if (https && ca == null) {
                return "https://" + address;
            }
            return "http://" + (https ? host(address) : address);
        }
        return files.startsWith("https://") ? files : "http://" + files;
    }

    /**
     * The files setting to save for an input: "https://host[:port]", "host[:port]"
     * (HTTP), null if nothing is entered, "" if the input is invalid, or over HTTPS while the API is
     * over HTTP (the game has no "https://" literal for its files) or a player CA is
     * given (the game's Java does not know it).
     */
    static String filesSetting(String input, boolean apiHttps, boolean withCa) {
        if (input == null || input.trim().isEmpty()) {
            return null;
        }
        Input s = read(input, false);
        if (s == null || (s.https && (!apiHttps || withCa))) {
            return "";
        }
        return s.https ? "https://" + s.address : s.address;
    }

    /** The host of a "host[:port]" or "[IPv6][:port]" address, without the port. */
    static String host(String a) {
        if (a == null) {
            return null;
        }
        int colon = a.lastIndexOf(':');
        return colon > a.lastIndexOf(']') ? a.substring(0, colon) : a;
    }

    /**
     * The certificates of a CA in PEM; null if the text contains none, or contains a private
     * key (pasted by mistake instead of the certificate).
     */
    public static Collection<? extends Certificate> readCa(String pem) {
        if (pem == null || pem.contains("PRIVATE KEY")) {
            return null;
        }
        try {
            Collection<? extends Certificate> c = CertificateFactory.getInstance("X.509")
                    .generateCertificates(new ByteArrayInputStream(pem.getBytes(StandardCharsets.US_ASCII)));
            return c.isEmpty() ? null : c;
        } catch (Exception unreadable) {
            return null;
        }
    }

    /**
     * HTTPS connections from Java (time zone, server test): the system authorities, like the native
     * code (cpp/bfmod.c), plus the player CA. CAs installed by the user in Android
     * (alias "user:") are not taken. The host name is still checked by HttpsURLConnection.
     */
    public static SSLSocketFactory socketFactory(String pem) throws Exception {
        KeyStore store = KeyStore.getInstance(KeyStore.getDefaultType());
        store.load(null, null);
        KeyStore system = KeyStore.getInstance("AndroidCAStore");
        system.load(null, null);
        for (Enumeration<String> names = system.aliases(); names.hasMoreElements(); ) {
            String name = names.nextElement();
            if (name.startsWith("system:")) {
                store.setCertificateEntry(name, system.getCertificate(name));
            }
        }
        Collection<? extends Certificate> authorities = readCa(pem);
        if (authorities != null) {
            int i = 0;
            for (Certificate c : authorities) {
                store.setCertificateEntry("player-" + i++, c);
            }
        }
        // An in-memory key store, built at each call: its aliases ("system:…", "player-N") are never
        // stored on the phone.
        TrustManagerFactory trust = TrustManagerFactory.getInstance(TrustManagerFactory.getDefaultAlgorithm());
        trust.init(store);
        SSLContext context = SSLContext.getInstance("TLS");
        context.init(null, trust.getTrustManagers(), null);
        return context.getSocketFactory();
    }

    /**
     * Normalises an input: "https://bf.example.org/" becomes the address "bf.example.org" with
     * https. Returns null if the input is not a valid address. The entered scheme takes precedence over
     * the checkbox.
     */
    static Input read(String text, boolean httpsChecked) {
        String t = text.trim().toLowerCase(Locale.ROOT);
        boolean h = httpsChecked;
        if (t.startsWith("https://")) {
            h = true;
            t = t.substring(8);
        } else if (t.startsWith("http://")) {
            h = false;
            t = t.substring(7);
        }
        while (t.endsWith("/")) {
            t = t.substring(0, t.length() - 1);
        }
        Matcher m = PATTERN.matcher(t);
        if (t.isEmpty() || t.length() > 200 || !m.matches()) {
            return null;
        }
        if (m.group(1) != null) {
            int port = Integer.parseInt(m.group(1));
            if (port < 1 || port > 65535) {
                return null;
            }
        }
        return new Input(t, h);
    }

    static final class Input {
        final String address;
        final boolean https;

        Input(String address, boolean https) {
            this.address = address;
            this.https = https;
        }

        String url(String path) {
            return (https ? "https://" : "http://") + address + path;
        }
    }
}
