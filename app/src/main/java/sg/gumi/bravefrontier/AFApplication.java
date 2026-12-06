package sg.gumi.bravefrontier;

import android.app.Application;

/**
 * The game's Application. The original initialised AppsFlyer (install tracking), removed from the client:
 * the SDK is always seen as not initialised.
 */
public class AFApplication extends Application {

    public static boolean appsflyerInitialized = false;

    public AFApplication() {
    }

    public static boolean isAppsflyerSDKInitialised() {
        return appsflyerInitialized;
    }

    @Override
    public void onCreate() {
        super.onCreate();
        // First: the preferences and notification channels of an older build get their current
        // names, before any component of the process reads them (bfclient.update.Update).
        bfclient.update.Update.run(this);
        // The chosen server, read before BraveFrontier loads libgame.so (bfclient.mod.Mod).
        bfclient.server.Server.load(this);
        bfclient.mod.Mod.init(this);
    }
}
