package com.soomla.billing;

/**
 * Remnant of Soomla's billing service: Google Play's In-app Billing v3 service is
 * removed from the client (see sg.gumi.util.GooglePlayBilling). Only consuming a purchase is
 * still called, and no purchase goes through.
 */
public class BillingServiceV3 {

    private BillingServiceV3() {
    }

    public static void consumePurchase(String signedData, String signature) {
    }
}
