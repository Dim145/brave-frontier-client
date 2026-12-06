package sg.gumi.bravefrontier;


final public class NotificationService {
    final public static String GCM_SENDER_ID = "821991734423";
    private static NotificationService instance;


    public NotificationService() {
    }

    public static NotificationService getInstance() {
        if (instance == null) { // singleton
            instance = new NotificationService();
        }
        return instance;
    }

    public void onCreate(BraveFrontier activity) {

    }

    /**
     * Called by the native code at every launch, always with true (AppDelegate::applicationDidFinishLaunching):
     * registers for the private server's push notifications, through UnifiedPush (bfclient.push).
     */
    public void setRemoteNotificationsEnable(BraveFrontier activity, boolean enable) {
        if (enable && activity != null) {
            bfclient.push.Push.start(activity);
        }
    }
}
