package bfclient.update;

import android.content.Context;
import android.content.SharedPreferences;
import android.util.Log;
import java.io.FileInputStream;
import java.nio.charset.StandardCharsets;
import java.util.Map;
import java.util.Set;

/**
 * Brings what an older build stored on the phone to the current names, before anything reads it.
 * Called first by the application (AFApplication.onCreate), which Android runs before any activity,
 * service or receiver of the process: the server screen, a direct start of the game (launcher,
 * shortcut, notification, recent apps), the UnifiedPush service and the mod loader all come after
 * it. Only in the main process: the ":remote" process of the game's alarms reads none of these
 * names, and two processes must not rewrite the same preferences file.
 *
 * <ul>
 * <li>Preferences "BFCLIENT": {@link StoredNames}, one commit (Android writes the file whole, after a
 * backup that it restores if the write is interrupted: either everything is renamed or nothing is,
 * and the next start does it again).</li>
 * <li>Notification channels: bfclient.push.Channels.migrate.</li>
 * </ul>
 * Both only write when an old name is still there; the next starts find nothing to do.
 */
public final class Update {

    private static final String TAG = "bfclient";

    private Update() {
    }

    public static void run(Context context) {
        if (!isMainProcess(context)) {
            return;
        }
        try {
            preferences(context.getSharedPreferences("BFCLIENT", 0));
        } catch (RuntimeException error) {
            Log.e(TAG, "preferences not renamed: " + error, error);
        }
        try {
            bfclient.push.Channels.migrate(context);
        } catch (RuntimeException error) {
            Log.e(TAG, "notification channels not renamed: " + error, error);
        }
    }

    static void preferences(SharedPreferences p) {
        StoredNames.Plan plan = StoredNames.plan(p.getAll());
        if (plan.isEmpty()) {
            return;
        }
        SharedPreferences.Editor e = p.edit();
        for (String key : plan.removals) {
            e.remove(key);
        }
        for (Map.Entry<String, Object> put : plan.puts.entrySet()) {
            Object v = put.getValue();
            if (v instanceof Boolean) {
                e.putBoolean(put.getKey(), (Boolean) v);
            } else if (v instanceof Integer) {
                e.putInt(put.getKey(), (Integer) v);
            } else if (v instanceof Long) {
                e.putLong(put.getKey(), (Long) v);
            } else if (v instanceof Float) {
                e.putFloat(put.getKey(), (Float) v);
            } else if (v instanceof Set) {
                @SuppressWarnings("unchecked")
                Set<String> set = (Set<String>) v;
                e.putStringSet(put.getKey(), set);
            } else {
                e.putString(put.getKey(), String.valueOf(v));
            }
        }
        boolean written = e.commit();
        Log.i(TAG, "preferences renamed: " + plan.puts.size() + " written, " + plan.removals.size()
                + " old keys removed" + (written ? "" : " (commit failed, again at the next start)"));
    }

    /** True in the application's main process (its name is the package name). */
    static boolean isMainProcess(Context context) {
        String name = null;
        if (android.os.Build.VERSION.SDK_INT >= 28) {
            name = android.app.Application.getProcessName();
        } else {
            try {
                FileInputStream in = new FileInputStream("/proc/self/cmdline");
                try {
                    byte[] b = new byte[256];
                    int n = in.read(b);
                    int end = 0;
                    while (end < n && b[end] != 0) {
                        end++;
                    }
                    name = new String(b, 0, end, StandardCharsets.UTF_8);
                } finally {
                    in.close();
                }
            } catch (Exception unreadable) {
                return true;
            }
        }
        return name == null || name.equals(context.getPackageName());
    }
}
