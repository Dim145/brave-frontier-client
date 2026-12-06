package sg.gumi.bravefrontier;

import android.content.Intent;
import java.util.List;
import org.cocos2dx.lib.Cocos2dxHelper;

/**
 * Facebook login, without the Facebook SDK (removed from the client).
 *
 * The methods keep their original names and signatures: the native code calls them and implements
 * the native methods. Nobody is ever logged in; a login request fails, on the
 * render thread, like a cancelled login.
 */
public class Facebook {

    final static public class FacebookNativeCallback implements Runnable {
        final public static int GET_FRIEND_LIST_FAIL = 4;
        final public static int GET_FRIEND_LIST_PERMISSION = 7;
        final public static int GET_FRIEND_LIST_RETRY = 8;
        final public static int GET_FRIEND_LIST_SUCCESS = 3;
        final public static int INVITE_FRIEND_FAIL = 6;
        final public static int INVITE_FRIEND_SUCCESS = 5;
        final public static int LOGIN_FAIL = 2;
        final public static int LOGIN_SUCCESS = 1;
        final int callback;
        final Object param;

        public FacebookNativeCallback(int i) {
            this.callback = i;
            this.param = null;
        }

        public FacebookNativeCallback(int status, Object param) {
            this.callback = status;
            this.param = param;
        }

        public void run() {
            if (!Cocos2dxHelper.isNativeLibraryLoaded()) {
                return;
            }
            if (callback == LOGIN_SUCCESS) {
                Facebook.onLoginSuccess();
            } else if (callback == LOGIN_FAIL) {
                Facebook.onLoginFail((param == null) ? "" : param.toString());
            }
        }

        public void startCall() {
            BraveFrontier.getActivity().getGLView().queueEvent(this);
        }
    }

    private static BraveFrontier mActivity;
    public static Facebook sFacebook;

    public Facebook(BraveFrontier activity) {
        sFacebook = this;
        mActivity = activity;
    }

    public static boolean callbackmanagerOnActivityResult(int requestCode, int resultCode, Intent data) {
        return false;
    }

    public static boolean checkForPermission(List<String> a) {
        return false;
    }

    public static String getAccessToken() {
        return "";
    }

    public static String getUserEmail() {
        return "";
    }

    public static String getUserId() {
        return "";
    }

    public static boolean isLoggedIn() {
        return false;
    }

    public static void login() {
        new FacebookNativeCallback(FacebookNativeCallback.LOGIN_FAIL, "Canceled").startCall();
    }

    public static void logout() {
    }

    native public static void onError(String error);

    native public static void onFacebookOperationCancelledException();

    native public static void onLoginFail(String error);

    native public static void onLoginSuccess();

    native public static void onUserLogin();

    public static void trackPurchase(float price, String countryCode) {
    }
}
