package bfclient.mod;

import android.util.Log;
import bfclient.server.Server;

/**
 * Mod loader (libbfmod.so, app/src/main/cpp). Called by BraveFrontier around the loading
 * of libgame.so: before, to load the mod; after, to point the game at the chosen server.
 * Without a chosen server, or if the mod does not load, the game keeps the host written in libgame.so.
 */
public final class Mod {

    private static final String TAG = "bfmod";
    private static boolean loaded;
    private static boolean gameLoaded;
    private static android.content.Context context;

    private Mod() {
    }

    /** Called by the application: the mod's functions need files from the assets. */
    public static void init(android.content.Context application) {
        context = application.getApplicationContext();
    }

    /** Before System.loadLibrary("game"). */
    public static void beforeGame() {
        try {
            System.loadLibrary("bfmod");
            loaded = true;
        } catch (Throwable error) {
            Log.w(TAG, "libbfmod missing: " + error);
        }
    }

    /** After System.loadLibrary("game"), before any request of the game. */
    public static void afterGame() {
        gameLoaded = true;
        if (!loaded) {
            return;
        }
        if (Server.isChosen()) {
            String error = apply(Server.address(), Server.https(), Server.ca(), Server.files());
            if (error != null) {
                Log.w(TAG, "server not applied (" + error + "), host written in libgame.so");
            }
            setting = signature(Server.address(), Server.https(), Server.ca(), Server.files());
        }
        // A failing module must not stop the game from starting (an exception here would make
        // the static block of BraveFrontier fail, and so the loading of the game).
        if (context != null) {
            try {
                Patches.apply(context);
            } catch (Throwable error) {
                Log.e(TAG, "modules not applied: " + error, error);
            }
        }
        replaceWithDecompiled();
        // The server's contract seen at the previous launch (shop password), then push
        // notifications: the stored registration, for the first Initialize request.
        if (context != null) {
            setServerContract(bfclient.push.Push.contract(context));
            bfclient.push.Push.forward(context);
        }
    }

    /**
     * The server's contract (GET /bf/push/config, 1 when it says none), for the password of the
     * Gems button (cpp/shop.c: "#shop" from contract 2 on, "#boutique" before). No effect as long as
     * libbfmod is not loaded in this process.
     */
    public static void setServerContract(int contract) {
        if (!loaded) {
            return;
        }
        try {
            serverContract(contract);
        } catch (Throwable error) {
            Log.w(TAG, "server contract not passed on: " + error);
        }
    }

    /**
     * The push registration ("upN|address|p256dh|auth|mask" or "upN|-") that the push module
     * (cpp/push.c) adds to the next Initialize request. No effect as long as libbfmod is not
     * loaded in this process (push service woken with the game closed): afterGame gives it again.
     */
    public static void setPushToken(String token) {
        if (!loaded || token == null) {
            return;
        }
        try {
            pushToken(token);
        } catch (Throwable error) {
            Log.w(TAG, "push: token not passed on: " + error);
        }
    }

    /** The server setting applied to the native code in this process; null if none. */
    private static String setting;

    private static String signature(String address, boolean https, String ca, String files) {
        return address + "|" + https + "|" + ca + "|" + files;
    }

    /**
     * True if this setting is the one the native code received when the game loaded (or if the mod
     * could not apply anything): otherwise, a restart is needed to take it.
     */
    public static boolean isSettingApplied(String address, boolean https, String ca, String files) {
        return !loaded || signature(address, https, ca, files).equals(setting);
    }

    /**
     * Game functions replaced by their decompiled version (decomp/), if the APK contains
     * libbfdecomp.so: it loads after libgame.so, which it depends on, and its table
     * bfdecomp_table says what to intercept.
     */
    private static void replaceWithDecompiled() {
        try {
            System.loadLibrary("bfdecomp");
        } catch (Throwable missing) {
            return;
        }
        Log.i(TAG, "decompiled: " + replace());
    }

    /** True if libgame.so is already loaded in this process (changing server then needs a restart). */
    public static boolean isGameLoaded() {
        return gameLoaded;
    }

    private static native String apply(String host, boolean https, String ca, String files);

    /** Puts the functions of libbfdecomp.so in place of the originals (cpp/replacements.c). */
    private static native String replace();

    /** Account page, transfer input, "Secure your account?" reminder (cpp/accounts.c): null if in place, otherwise the reason. */
    static native String accounts();

    /** Phone language, choice in the options, French column (cpp/language.c): null if in place, otherwise the reason. */
    static native String language();

    /** Server time in the server's time zone, if it sends it (cpp/time.c): null if in place, otherwise the reason. */
    static native String time();

    /** Server time zone, read by {@link ServerTimeZone}: offset in seconds east of UTC, abbreviation. */
    static native void timeZone(int offset, String abbreviation);

    /** Gems button to the shop page (cpp/shop.c), after accounts(): null if in place, otherwise the reason. */
    static native String shop();

    /**
     * "Multi Summon" button on gem gates, 10 summons in one request (cpp/multisummon.c): null if in
     * place, otherwise the reason.
     */
    static native String multiSummon();

    /**
     * Files erased by a new row of F_RELOAD_FILE_MST downloaded again from this launch on
     * (cpp/reload.c): null if in place, otherwise the reason.
     */
    static native String reload();

    /**
     * Vortex frames of the dungeons that never close show the server's "∞" text instead of
     * staying empty (cpp/plate.c): null if in place, otherwise the reason.
     */
    static native String plate();

    /**
     * The News page sits on its popup on screens taller than 2:1 (cpp/newspage.c): null if in
     * place, otherwise the reason.
     */
    static native String newsPage();

    /**
     * The game's network thread waits at most 10 ms when curl asks for nothing (instead of 1 s, lost
     * after each TLS handshake) (cpp/connection.c): null if in place, otherwise the reason.
     */
    static native String networkWait();

    /**
     * API connections kept open from one request to the next (keep-alive, up to the timeout
     * announced by the server, see {@link #keepAlive}) (cpp/connection.c): null if in place, otherwise the reason.
     */
    static native String connection();

    /**
     * Idle timeout that the server announces (X-BF-Keep-Alive, read by {@link ServerTimeZone}): the
     * connections are kept until this timeout minus 10 s (50 s without announcement).
     */
    static native void keepAlive(int seconds);

    /**
     * TLS sessions resumed from one API connection to the next (abbreviated handshake, in memory
     * only) (cpp/session.c): null if in place, otherwise the reason.
     */
    static native String session();

    /**
     * Push registration added to the Initialize request (key dzhBs92A) by a hook on
     * JsonNode::addParam at the return 0x13a52ec (cpp/push.c): null if in place, otherwise the reason.
     */
    static native String push();

    /** The token that push() adds; kept behind a lock (Java thread against the game's network thread). */
    private static native void pushToken(String token);

    /** The server's contract, read by the shop module (cpp/shop.c). */
    private static native void serverContract(int contract);
}
