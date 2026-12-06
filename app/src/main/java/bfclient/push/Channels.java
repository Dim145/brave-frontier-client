package bfclient.push;

import android.app.NotificationChannel;
import android.app.NotificationChannelGroup;
import android.app.NotificationManager;
import android.content.Context;
import android.os.Build;
import android.util.Log;
import sg.gumi.bravefrontier.R;

/**
 * One Android channel per push notification category (bf_push_raid, bf_push_event, bf_push_gift,
 * bf_push_friend, bf_push_server), of normal importance: sound and banner, unlike the quiet channel
 * of the game's local notifications. The player turns off a category in the app's Android settings;
 * the client tells the server (mask), which sends nothing more to it.
 */
public final class Channels {

    private static final String GROUP = "bf_push";

    private Channels() {
    }

    static String id(String category) {
        return "bf_push_" + category;
    }

    static void create(Context ctx) {
        if (Build.VERSION.SDK_INT < 26) {
            return;
        }
        NotificationManager nm = ctx.getSystemService(NotificationManager.class);
        if (nm == null) {
            return;
        }
        // Before anything creates a new channel with its default settings.
        migrate(nm, ctx);
        nm.createNotificationChannelGroup(new NotificationChannelGroup(GROUP, ctx.getString(R.string.push_group)));
        for (int i = 0; i < Payload.CATEGORIES.length; i++) {
            NotificationChannel channel = new NotificationChannel(id(Payload.CATEGORIES[i]), ctx.getString(NAMES[i]),
                    NotificationManager.IMPORTANCE_DEFAULT);
            channel.setDescription(ctx.getString(DETAILS[i]));
            channel.setGroup(GROUP);
            // Re-creating an existing channel only changes its name and description: the player's choice stays.
            nm.createNotificationChannel(channel);
        }
    }

    private static final int[] NAMES = {R.string.push_channel_raid, R.string.push_channel_event,
            R.string.push_channel_gift, R.string.push_channel_friend, R.string.push_channel_server};
    private static final int[] DETAILS = {R.string.push_channel_raid_detail, R.string.push_channel_event_detail,
            R.string.push_channel_gift_detail, R.string.push_channel_friend_detail, R.string.push_channel_server_detail};

    /**
     * Builds older than 2026-12-06 named four channels with the words of contract 1
     * (bf_push_evenement, bf_push_cadeau, bf_push_ami, bf_push_serveur; bf_push_raid is the same).
     * Android keeps a channel's settings under its id and lets the app read some of them back: each
     * old channel still there gives its settings to the new one, created with them if it does not
     * exist yet, then it is deleted. Carried over: the importance (a blocked channel stays blocked,
     * a lowered or raised one keeps its level), the sound, vibration and its pattern, the light and its
     * colour, the badge, a lock-screen visibility of private or secret. Not carried over (Android
     * does not let an app set them): "override Do Not Disturb" (needs the Do Not Disturb access), a
     * public lock-screen visibility, and the conversation and bubble settings. Called by
     * bfclient.update.Update at each start of the main process, and by {@link #create}; once the old
     * channels are deleted it does nothing.
     */
    public static void migrate(Context ctx) {
        if (Build.VERSION.SDK_INT < 26) {
            return;
        }
        NotificationManager nm = ctx.getSystemService(NotificationManager.class);
        if (nm != null) {
            migrate(nm, ctx);
        }
    }

    private static void migrate(NotificationManager nm, Context ctx) {
        for (int i = 0; i < Payload.CATEGORIES.length; i++) {
            String oldId = id(Payload.CONTRACT1_CATEGORIES[i]);
            String newId = id(Payload.CATEGORIES[i]);
            if (oldId.equals(newId)) {
                continue;
            }
            NotificationChannel old = nm.getNotificationChannel(oldId);
            if (old == null) {
                continue;
            }
            if (nm.getNotificationChannel(newId) == null) {
                nm.createNotificationChannelGroup(new NotificationChannelGroup(GROUP, ctx.getString(R.string.push_group)));
                NotificationChannel c = new NotificationChannel(newId, ctx.getString(NAMES[i]), old.getImportance());
                c.setDescription(ctx.getString(DETAILS[i]));
                c.setGroup(GROUP);
                c.setSound(old.getSound(), old.getAudioAttributes());
                c.enableVibration(old.shouldVibrate());
                c.setVibrationPattern(old.getVibrationPattern());
                c.enableLights(old.shouldShowLights());
                c.setLightColor(old.getLightColor());
                c.setShowBadge(old.canShowBadge());
                c.setLockscreenVisibility(old.getLockscreenVisibility());
                c.setBypassDnd(old.canBypassDnd());
                nm.createNotificationChannel(c);
            }
            nm.deleteNotificationChannel(oldId);
            Log.i(Push.TAG, "notification channel " + oldId + " renamed " + newId + " (importance "
                    + old.getImportance() + ")");
        }
    }
}
