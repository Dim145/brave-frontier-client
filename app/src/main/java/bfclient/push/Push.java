package bfclient.push;

import android.app.Activity;
import android.app.NotificationChannel;
import android.app.NotificationManager;
import android.content.Context;
import android.content.SharedPreferences;
import android.os.Build;
import android.os.Handler;
import android.os.Looper;
import android.util.Log;
import bfclient.mod.Mod;
import bfclient.server.Server;
import java.io.ByteArrayOutputStream;
import java.io.InputStream;
import java.net.HttpURLConnection;
import java.net.URL;
import java.nio.charset.StandardCharsets;
import javax.net.ssl.HttpsURLConnection;
import org.json.JSONObject;
import org.unifiedpush.android.connector.UnifiedPush;

/**
 * Push notifications through UnifiedPush (private server, docs/push-notifications.md of the server). The game
 * calls setRemoteNotificationsEnable(true) at each launch: the client then reads the VAPID key
 * of the server (GET /bf/push/config; 404: server without push, nothing is registered), then registers
 * with the installed distributor (ntfy, for example). The address returned by the distributor goes
 * to the server in the next Initialize request: the native mod adds it (key dzhBs92A,
 * cpp/push.c), under the player's session. Without a distributor, the game says nothing: the screen
 * {@link NotificationsActivity} (long press on the icon) explains what to install.
 *
 * Contract with the server (§ 3.2 and 3.4 of that document): /bf/push/config announces it
 * ("contract": 2; absent from an older server, which only knows contract 1). The client registers
 * with "up2|…" (and unregisters with "up2|-") when the server announces 2 or more, with "up1|…"
 * otherwise; the contract seen last is kept ("server_contract") for the next launch, whose
 * Initialize may leave before the server answers, and for the shop password (cpp/shop.c).
 */
public final class Push {

    static final String TAG = "bfpush";
    /** The client's UnifiedPush instance (only one). */
    static final String INSTANCE = "default";
    static final String CONFIG_PATH = "/bf/push/config";
    /** F-Droid page of the recommended distributor. */
    static final String NTFY_FDROID = "https://f-droid.org/packages/io.heckel.ntfy/";

    private static final String PREFS = "BFCLIENT";
    private static final String KEY_ADDRESS = "push_address";
    private static final String KEY_P256DH = "push_p256dh";
    private static final String KEY_AUTH = "push_auth";
    private static final String KEY_EVER_REGISTERED = "push_ever_registered";
    private static final String KEY_STATE = "push_state";
    private static final String KEY_DISABLED = "push_disabled";
    /** The contract the server announced last (1 if it said none); absent: never read. */
    private static final String KEY_CONTRACT = "server_contract";

    /** States read by {@link NotificationsActivity}. */
    static final String STATE_UNKNOWN = "";
    static final String STATE_NO_SERVER = "no_server";
    static final String STATE_NO_DISTRIBUTOR = "no_distributor";
    static final String STATE_FAILED = "failed";
    static final String STATE_REGISTERED = "registered";

    private Push() {
    }

    static SharedPreferences prefs(Context c) {
        return c.getApplicationContext().getSharedPreferences(PREFS, 0);
    }

    /** Called by the game (NotificationService.setRemoteNotificationsEnable) at each launch. */
    public static void start(final Activity activity) {
        final Context ctx = activity.getApplicationContext();
        Channels.create(ctx);
        if (!Server.isChosen() || prefs(ctx).getBoolean(KEY_DISABLED, false)) {
            return;
        }
        final String url = (Server.https() ? "https://" : "http://") + Server.address() + CONFIG_PATH;
        final String ca = Server.ca();
        Thread thread = new Thread(new Runnable() {
            public void run() {
                Config config = readConfig(url, ca);
                if (config != null) {
                    contract(ctx, config.contract);
                }
                final String vapid = config == null ? null : config.vapid;
                if (vapid == null) {
                    state(ctx, STATE_NO_SERVER);
                    return;
                }
                new Handler(Looper.getMainLooper()).post(new Runnable() {
                    public void run() {
                        register(activity, vapid);
                    }
                });
            }
        }, "bfpush-config");
        thread.setDaemon(true);
        thread.start();
    }

    /** The current distributor (or the default one), then the registration. On the UI thread. */
    static void register(final Activity activity, final String vapid) {
        final Context ctx = activity.getApplicationContext();
        try {
            UnifiedPush.tryUseCurrentOrDefaultDistributor(activity, ok -> {
                if (ok) {
                    UnifiedPush.register(ctx, INSTANCE, "Brave Frontier", vapid);
                } else {
                    state(ctx, STATE_NO_DISTRIBUTOR);
                    lost(ctx);
                }
                return kotlin.Unit.INSTANCE;
            });
        } catch (RuntimeException error) {
            Log.w(TAG, "UnifiedPush registration: " + error);
            state(ctx, STATE_FAILED);
        }
    }

    /** What GET /bf/push/config says. */
    static final class Config {
        /** The VAPID key; null when the server has no push notifications (any answer but 200). */
        final String vapid;
        /** The contract: "contract", 1 when absent or when the server has no push notifications. */
        final int contract;

        Config(String vapid, int contract) {
            this.vapid = vapid;
            this.contract = contract;
        }
    }

    /** The server's push configuration; null if it does not answer. */
    static Config readConfig(String url, String ca) {
        for (int attempt = 0; attempt < 3; attempt++) {
            HttpURLConnection connection = null;
            try {
                connection = (HttpURLConnection) new URL(url).openConnection();
                if (ca != null && connection instanceof HttpsURLConnection) {
                    ((HttpsURLConnection) connection).setSSLSocketFactory(Server.socketFactory(ca));
                }
                connection.setConnectTimeout(8000);
                connection.setReadTimeout(8000);
                connection.setInstanceFollowRedirects(false);
                int code = connection.getResponseCode();
                if (code != 200) {
                    Log.i(TAG, "server without push notifications (HTTP " + code + ")");
                    return new Config(null, 1);
                }
                InputStream input = connection.getInputStream();
                ByteArrayOutputStream received = new ByteArrayOutputStream();
                byte[] buffer = new byte[1024];
                for (int n; (n = input.read(buffer)) > 0 && received.size() < 4096; ) {
                    received.write(buffer, 0, n);
                }
                JSONObject json = new JSONObject(new String(received.toByteArray(), StandardCharsets.UTF_8));
                String vapid = json.optString("vapid", "");
                int contract = Math.max(1, json.optInt("contract", 1));
                return new Config(vapid.matches("[A-Za-z0-9_-]{80,100}") ? vapid : null, contract);
            } catch (Exception error) {
                Log.i(TAG, "push config: " + error);
            } finally {
                if (connection != null) {
                    connection.disconnect();
                }
            }
            try {
                Thread.sleep(2000L * (attempt + 1));
            } catch (InterruptedException interrupted) {
                return null;
            }
        }
        return null;
    }

    /** The distributor gave an address (UnifiedPushService.onNewEndpoint). */
    static void newAddress(Context ctx, String address, String p256dh, String auth) {
        prefs(ctx).edit().putString(KEY_ADDRESS, address).putString(KEY_P256DH, p256dh).putString(KEY_AUTH, auth)
                .putBoolean(KEY_EVER_REGISTERED, true).putString(KEY_STATE, STATE_REGISTERED).apply();
        forward(ctx);
    }

    /** No registration any more (unregistered by the distributor, or no distributor left). */
    static void lost(Context ctx) {
        prefs(ctx).edit().remove(KEY_ADDRESS).remove(KEY_P256DH).remove(KEY_AUTH).apply();
        forward(ctx);
    }

    /**
     * The contract the server announced: kept for the next launch, given to the shop module, and,
     * when it changes the registration prefix, the registration is given again to the mod.
     */
    static void contract(Context ctx, int contract) {
        SharedPreferences p = prefs(ctx);
        int before = p.getInt(KEY_CONTRACT, 1);
        if (!p.contains(KEY_CONTRACT) || before != contract) {
            p.edit().putInt(KEY_CONTRACT, contract).apply();
        }
        Mod.setServerContract(contract);
        if (!prefix(before).equals(prefix(contract))) {
            Log.i(TAG, "server contract " + contract + ": registration as " + prefix(contract));
            forward(ctx);
        }
    }

    /** The contract seen last; 1 if none. */
    public static int contract(Context ctx) {
        return prefs(ctx).getInt(KEY_CONTRACT, 1);
    }

    /** The registration prefix of a contract. */
    static String prefix(int contract) {
        return contract >= 2 ? "up2" : "up1";
    }

    static void state(Context ctx, String state) {
        prefs(ctx).edit().putString(KEY_STATE, state).apply();
    }

    static String state(Context ctx) {
        return prefs(ctx).getString(KEY_STATE, STATE_UNKNOWN);
    }

    static String address(Context ctx) {
        return prefs(ctx).getString(KEY_ADDRESS, null);
    }

    /** The player turns push off (or back on) from the Notifications screen. */
    static void setDisabled(Context ctx, boolean disabled) {
        prefs(ctx).edit().putBoolean(KEY_DISABLED, disabled).apply();
        if (disabled) {
            try {
                UnifiedPush.unregister(ctx, INSTANCE);
            } catch (RuntimeException ignored) {
                // no distributor: nothing to undo
            }
            lost(ctx);
            state(ctx, STATE_UNKNOWN);
        }
    }

    /**
     * Forgets this server's registration before its data is erased for another server: the
     * distributor drops it and the next Initialize (sent to the new server) carries no old endpoint
     * or keys. The player's choice to turn push off is kept.
     */
    public static void forget(Context ctx) {
        try {
            UnifiedPush.unregister(ctx, INSTANCE);
        } catch (RuntimeException ignored) {
            // no distributor: nothing to undo
        }
        prefs(ctx).edit().remove(KEY_ADDRESS).remove(KEY_P256DH).remove(KEY_AUTH).remove(KEY_EVER_REGISTERED)
                .remove(KEY_STATE).remove(KEY_CONTRACT).commit();
    }

    static boolean isDisabled(Context ctx) {
        return prefs(ctx).getBoolean(KEY_DISABLED, false);
    }

    /**
     * The string for the server: "upN|address|p256dh|auth|mask"; "upN|-" after a
     * lost registration; null if the client was never registered (nothing to tell the server).
     * N: 2 if the server announced contract 2 or later, 1 otherwise.
     */
    static String token(Context ctx) {
        SharedPreferences p = prefs(ctx);
        String up = prefix(p.getInt(KEY_CONTRACT, 1));
        String address = p.getString(KEY_ADDRESS, null);
        String key = p.getString(KEY_P256DH, null);
        String auth = p.getString(KEY_AUTH, null);
        if (address == null || key == null || auth == null || p.getBoolean(KEY_DISABLED, false)) {
            return p.getBoolean(KEY_EVER_REGISTERED, false) ? up + "|-" : null;
        }
        if (address.contains("|") || key.contains("|") || auth.contains("|")) {
            return up + "|-";
        }
        return up + "|" + address + "|" + key + "|" + auth + "|" + mask(ctx);
    }

    /** The allowed categories: app notifications enabled, channel not disabled. */
    static int mask(Context ctx) {
        NotificationManager nm = (NotificationManager) ctx.getSystemService(Context.NOTIFICATION_SERVICE);
        if (nm == null || (Build.VERSION.SDK_INT >= 24 && !nm.areNotificationsEnabled())) {
            return 0;
        }
        int mask = 0;
        for (int i = 0; i < Payload.CATEGORIES.length; i++) {
            boolean allowed = true;
            if (Build.VERSION.SDK_INT >= 26) {
                NotificationChannel channel = nm.getNotificationChannel(Channels.id(Payload.CATEGORIES[i]));
                allowed = channel == null || channel.getImportance() != NotificationManager.IMPORTANCE_NONE;
            }
            if (allowed) {
                mask |= 1 << i;
            }
        }
        return mask;
    }

    /**
     * Gives the string to the native mod, which adds it to the next Initialize request. No effect if
     * the game is not loaded in this process: Mod.afterGame asks for it again before any request.
     */
    public static void forward(Context ctx) {
        String token = token(ctx);
        if (token != null) {
            Mod.setPushToken(token);
        }
    }
}
