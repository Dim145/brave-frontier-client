package bfclient.push;

import android.app.Notification;
import android.app.NotificationManager;
import android.app.PendingIntent;
import android.content.Context;
import android.content.Intent;
import android.os.Build;
import android.util.Log;
import java.nio.charset.StandardCharsets;
import org.json.JSONObject;
import org.unifiedpush.android.connector.FailedReason;
import org.unifiedpush.android.connector.PushService;
import org.unifiedpush.android.connector.data.PushEndpoint;
import org.unifiedpush.android.connector.data.PushMessage;
import sg.gumi.bravefrontier.R;

/**
 * The client's UnifiedPush service (declared in the manifest, not exported). The distributor wakes
 * it, in the game's process, without loading libgame.so: a new endpoint is kept for the
 * next login, a message is shown on behalf of the game.
 *
 * Named ServicePush in builds older than 2026-12-06. Nothing outside the app names this class: the
 * distributor only keeps the package name and sends its broadcasts to the connector library's own
 * receiver, which finds this service by the action of its intent filter
 * (org.unifiedpush.android.connector.PUSH_EVENT) within the package.
 *
 * Server payload (already decrypted by the library): {"v":2,"c":"raid","t":"…","b":"…","g":"…"}, or
 * "v":1 with the words of contract 1 ({@link Payload}).
 */
public final class UnifiedPushService extends PushService {

    @Override
    public void onNewEndpoint(PushEndpoint address, String instance) {
        if (address.getPubKeySet() == null) {
            Log.w(Push.TAG, "endpoint without encryption keys: ignored");
            return;
        }
        Log.i(Push.TAG, "push endpoint received" + (address.getTemporary() ? " (temporary)" : ""));
        Push.newAddress(this, address.getUrl(), address.getPubKeySet().getPubKey(), address.getPubKeySet().getAuth());
    }

    @Override
    public void onMessage(PushMessage message, String instance) {
        if (!message.getDecrypted()) {
            // A message the library could not decrypt does not come from our server.
            Log.w(Push.TAG, "message not encrypted for this device: dropped");
            return;
        }
        try {
            JSONObject json = new JSONObject(new String(message.getContent(), StandardCharsets.UTF_8));
            Payload p = Payload.read(json.optInt("v", 0), json.optString("c", ""), json.optString("t", ""),
                    json.optString("b", ""), json.optString("g", ""));
            if (p == null) {
                Log.w(Push.TAG, "message rejected (version, category or text)");
                return;
            }
            show(this, p.category, p.title, p.body, p.tag);
        } catch (Exception error) {
            Log.w(Push.TAG, "unreadable message: " + error);
        }
    }

    @Override
    public void onRegistrationFailed(FailedReason reason, String instance) {
        Log.w(Push.TAG, "registration rejected by the distributor: " + reason);
        Push.state(this, Push.STATE_FAILED);
    }

    @Override
    public void onUnregistered(String instance) {
        Log.i(Push.TAG, "unregistered by the distributor");
        Push.lost(this);
    }

    static void show(Context ctx, String category, String title, String text, String tag) {
        NotificationManager nm = (NotificationManager) ctx.getSystemService(Context.NOTIFICATION_SERVICE);
        if (nm == null) {
            return;
        }
        Channels.create(ctx);
        // The launch intent: the game comes back to the foreground if it is running, otherwise it starts with
        // the server choice, which goes straight to the game.
        Intent open = ctx.getPackageManager().getLaunchIntentForPackage(ctx.getPackageName());
        if (open == null) {
            return;
        }
        open.addFlags(Intent.FLAG_ACTIVITY_NEW_TASK | Intent.FLAG_ACTIVITY_RESET_TASK_IF_NEEDED);
        int flags = PendingIntent.FLAG_UPDATE_CURRENT;
        if (Build.VERSION.SDK_INT >= 23) {
            flags |= PendingIntent.FLAG_IMMUTABLE;
        }
        PendingIntent pi = PendingIntent.getActivity(ctx, category.hashCode(), open, flags);
        Notification.Builder b = Build.VERSION.SDK_INT >= 26
                ? new Notification.Builder(ctx, Channels.id(category))
                : new Notification.Builder(ctx);
        b.setSmallIcon(R.drawable.ic_stat_notify_icon)
                .setContentTitle(title.isEmpty() ? ctx.getString(R.string.app_name) : title)
                .setContentText(text)
                .setStyle(new Notification.BigTextStyle().bigText(text))
                .setAutoCancel(true)
                .setContentIntent(pi);
        // Same tag: the notification replaces the previous one (never a burst of ten "outpost taken").
        nm.notify(tag.isEmpty() ? null : tag, category.hashCode(), b.build());
    }
}
