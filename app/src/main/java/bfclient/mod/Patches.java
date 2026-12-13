package bfclient.mod;

import android.content.Context;
import android.content.res.AssetManager;
import android.util.Log;
import java.io.BufferedReader;
import java.io.InputStreamReader;
import java.nio.charset.StandardCharsets;
import java.util.Set;

/**
 * Functions of libgame.so added at run time by the mod, in C (cpp/accounts.c, cpp/language.c,
 * cpp/shop.c, cpp/time.c, cpp/connection.c, cpp/session.c, cpp/push.c, cpp/reload.c,
 * cpp/multisummon.c), one module per id: accounts (Account page, transfer screen, "Secure your
 * account?" reminder); language (phone language, choice in the options, French column); time
 * (server time and time zone, see {@link ServerTimeZone}); wait (the network thread no longer
 * sleeps 1 s after each TLS handshake); connection (API connections kept open from one request to
 * the next); session (TLS sessions resumed from one connection to the next); push (UnifiedPush
 * registration added to Initialize); reload (files erased by F_RELOAD_FILE_MST downloaded again
 * from this launch on, for example a seasonal theme); multisummon (Multi Summon button on gem
 * gates, cpp/multisummon.c); shop (Gems button to the shop page). Each one is applied only if what
 * it needs is there, and none whose id is in the "disabled_mods" preference (ids separated by
 * commas or spaces).
 */
final class Patches {

    private static final String TAG = "bfmod";

    private Patches() {
    }

    static void apply(Context context) {
        AssetManager assets = context.getAssets();
        Set<String> disabled = ModIds.parse(context.getSharedPreferences("BFCLIENT", 0).getString("disabled_mods", ""));
        boolean accounts = false;
        boolean time = false;
        boolean connection = false;
        if (!disabled.contains("accounts")) {
            if (exists(assets, "layout_title_transfer_code_input.csv") && exists(assets, "menu_bf_account_btn1.png")) {
                String error = Mod.accounts();
                if (error != null) {
                    Log.w(TAG, "accounts: not applied (" + error + ")");
                } else {
                    Log.i(TAG, "accounts: in place");
                    accounts = true;
                }
            } else {
                Log.w(TAG, "accounts: transfer screen files missing from the APK, not applied");
            }
        }
        if (!disabled.contains("language")) {
            if (hasSevenColumns(assets) && exists(assets, "fr_agree_btn_label1.png")) {
                String error = Mod.language();
                if (error != null) {
                    Log.w(TAG, "language: not applied (" + error + ")");
                } else {
                    Log.i(TAG, "language: in place");
                }
            } else {
                Log.w(TAG, "language: text_local.csv without French column, not applied");
            }
        }
        if (!disabled.contains("time")) {
            // no file needed: without a time zone sent by the server, the time stays "PST"
            String error = Mod.time();
            if (error != null) {
                Log.w(TAG, "time: not applied (" + error + ")");
            } else {
                Log.i(TAG, "time: in place");
                time = true;
            }
        }
        if (!disabled.contains("wait")) {
            // no file needed: only the wait timeout of the network thread changes
            String error = Mod.networkWait();
            if (error != null) {
                Log.w(TAG, "wait: not applied (" + error + ")");
            } else {
                Log.i(TAG, "wait: in place");
            }
        }
        if (!disabled.contains("connection")) {
            // no file needed: the server only sees a reused HTTP connection
            String error = Mod.connection();
            if (error != null) {
                Log.w(TAG, "connection: not applied (" + error + ")");
            } else {
                Log.i(TAG, "connection: in place");
                connection = true;
            }
        }
        if (!disabled.contains("session")) {
            // no file needed: without a kept session, the TLS handshake stays full
            String error = Mod.session();
            if (error != null) {
                Log.w(TAG, "session: not applied (" + error + ")");
            } else {
                Log.i(TAG, "session: in place");
            }
        }
        if (!disabled.contains("push")) {
            // no file needed: without a registration set (bfclient.push), Initialize does not change
            String error = Mod.push();
            if (error != null) {
                Log.w(TAG, "push: not applied (" + error + ")");
            } else {
                Log.i(TAG, "push: in place");
            }
        }
        if (time || connection) {
            // getServerTimeZone.php: the server's time zone (time) and its idle timeout (connection)
            ServerTimeZone.request(time, connection);
        }
        if (!disabled.contains("reload")) {
            // no file needed: without a new row of F_RELOAD_FILE_MST, nothing changes
            String error = Mod.reload();
            if (error != null) {
                Log.w(TAG, "reload: not applied (" + error + ")");
            } else {
                Log.i(TAG, "reload: in place");
            }
        }
        if (!disabled.contains("plate")) {
            // no file needed: the text comes with the PermitPlace rows of the server
            String error = Mod.plate();
            if (error != null) {
                Log.w(TAG, "plate: not applied (" + error + ")");
            } else {
                Log.i(TAG, "plate: in place");
            }
        }
        if (!disabled.contains("newspage")) {
            // no file needed: the position comes from the game's own screen offset
            String error = Mod.newsPage();
            if (error != null) {
                Log.w(TAG, "newspage: not applied (" + error + ")");
            } else {
                Log.i(TAG, "newspage: in place");
            }
        }
        if (!disabled.contains("multisummon")) {
            // no file needed: the button's image is the Honor gates' one, downloaded with the game files
            String error = Mod.multiSummon();
            if (error != null) {
                Log.w(TAG, "multisummon: not applied (" + error + ")");
            } else {
                Log.i(TAG, "multisummon: in place");
            }
        }
        if (!disabled.contains("shop")) {
            if (accounts) {
                // shop_response calls account_handle, from accounts
                String error = Mod.shop();
                if (error != null) {
                    Log.w(TAG, "shop: not applied (" + error + ")");
                } else {
                    Log.i(TAG, "shop: in place");
                }
            } else {
                Log.w(TAG, "shop: needs accounts, not applied");
            }
        }
    }

    private static boolean exists(AssetManager assets, String name) {
        try {
            assets.open(name).close();
            return true;
        } catch (Exception absent) {
            return false;
        }
    }

    /** text_local.csv with its seventh value (French column): without it, choosing French would crash. */
    private static boolean hasSevenColumns(AssetManager assets) {
        try {
            BufferedReader reader = new BufferedReader(new InputStreamReader(assets.open("text_local.csv"), StandardCharsets.UTF_8));
            try {
                String line = reader.readLine();
                // key then values separated by "^": 6 original separators, 7 with French
                return line != null && line.split("\\^", -1).length >= 8;
            } finally {
                reader.close();
            }
        } catch (Exception absent) {
            return false;
        }
    }
}
