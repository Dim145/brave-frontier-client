package sg.gumi.util;

import android.os.Handler;
import android.os.Looper;
import android.util.Log;
import com.soomla.store.StoreController;

/**
 * Google Play purchases, without the billing library (removed from the client).
 *
 * Our server sells nothing through Google Play: the shop goes through its web page. No price
 * is loaded; a requested purchase fails at once, through the same path as a rejected payment
 * in the original (onPurchaseStateChange with empty data).
 */
public class GooglePlayBilling {

    private static final String TAG = "GooglePlayBilling";
    private final Handler mHandler = new Handler(Looper.getMainLooper());

    public GooglePlayBilling() {
    }

    public void OldRequestPurchase() {
    }

    public void OldSyncItemPricesAndPurchasesThread() {
    }

    public void RequestPurchase(String productId) {
        Log.w(TAG, "Google Play purchase unavailable: " + productId);
        mHandler.post(new Runnable() {
            public void run() {
                StoreController.getInstance().onPurchaseStateChange("", "", "");
            }
        });
    }

    public void SyncItemPricesAndPurchasesThread() {
    }

    public boolean bindToMarketBillingService() {
        return false;
    }

    public void initialize() {
    }

    public boolean runOrWaitRequest() {
        return false;
    }
}
