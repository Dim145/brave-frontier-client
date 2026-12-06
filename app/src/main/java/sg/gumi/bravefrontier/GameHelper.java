package sg.gumi.bravefrontier;

import android.app.Activity;
import android.content.Intent;
import android.os.Handler;
import android.os.Looper;
import org.cocos2dx.lib.Cocos2dxHelper;

/**
 * Google Play Games, without the Google Play services (removed from the client).
 *
 * The player is never signed in. Like the original without a Google account: at startup, a sign-in
 * failure is reported to the native code one second later; a sign-in requested by the
 * player fails too.
 */
final public class GameHelper extends GameService implements GameService.GameHelperListener {

    static class SignInFailedTask implements Runnable {
        public void run() {
            if (Cocos2dxHelper.isNativeLibraryLoaded()) {
                BraveFrontier.onGPGSSignInFailed();
            }
        }
    }

    static class SignOutSuccessTask implements Runnable {
        public void run() {
            if (Cocos2dxHelper.isNativeLibraryLoaded()) {
                BraveFrontier.onGPGSSignOutSucceeded();
            }
        }
    }

    final private Handler mHandler;

    public GameHelper(Activity activity) {
        super(activity);
        mHandler = new Handler(Looper.getMainLooper());
    }

    public void beginUserInitiatedSignIn() {
        debugLog("beginUserInitiatedSignIn: Google Play Games missing");
        onSignInFailed();
    }

    public Object getAppStateClient() {
        return null;
    }

    public GameService.GameHelperListener getGameHelperListener() {
        return this;
    }

    public Object getGamesClient() {
        return null;
    }

    public String getInvitationId() {
        return null;
    }

    public String getScopes() {
        return "";
    }

    public String[] getScopesArray() {
        return new String[0];
    }

    public int getSignInCancellations() {
        return 0;
    }

    public GameService.SignInFailureReason getSignInError() {
        return null;
    }

    public boolean hasSignInError() {
        return false;
    }

    public boolean isSignedIn() {
        return false;
    }

    public void onActivityResult(int requestId, int responseId, Intent intent) {
    }

    public void onPause(Activity activity) {
    }

    public void onResume(Activity activity) {
    }

    public void onSignInFailed() {
        mHandler.post(new SignInFailedTask());
    }

    public void onSignInSucceeded() {
    }

    public void onSignOutSucceeded() {
        mHandler.post(new SignOutSuccessTask());
    }

    public void onStart(Activity activity) {
        mActivity = activity;
        mHandler.postDelayed(new SignInFailedTask(), 1000L);
    }

    public void onStop(Activity activity) {
    }

    public void reconnectClients(int client) {
    }

    public void setup(GameService.GameHelperListener listener, int reqClients, String[] args) {
    }

    public void showAchievements() {
    }

    public void signOut() {
        onSignOutSucceeded();
    }

    public void unlockAchievement(String id) {
    }

    public void updateLeaderboard(int value, String name) {
    }
}
