package bfclient.push;

import android.app.Activity;
import android.app.NotificationManager;
import android.content.ActivityNotFoundException;
import android.content.Context;
import android.content.Intent;
import android.content.pm.ApplicationInfo;
import android.content.pm.PackageManager;
import android.graphics.Color;
import android.net.Uri;
import android.os.Build;
import android.os.Bundle;
import android.provider.Settings;
import android.util.TypedValue;
import android.view.Gravity;
import android.view.View;
import android.widget.Button;
import android.widget.LinearLayout;
import android.widget.ScrollView;
import android.widget.TextView;
import org.unifiedpush.android.connector.UnifiedPush;
import sg.gumi.bravefrontier.R;

/**
 * The "Notifications" screen (shortcut from a long press on the icon): the state of push notifications,
 * the choice of the UnifiedPush distributor, the categories (Android settings), the link to ntfy on
 * F-Droid, and a switch to turn them off on this phone.
 */
public final class NotificationsActivity extends Activity {

    private TextView state;
    private TextView distributor;
    private Button toggle;

    @Override
    protected void onCreate(Bundle savedState) {
        super.onCreate(savedState);
        bfclient.server.Server.load(this);
        Channels.create(this);
        LinearLayout column = new LinearLayout(this);
        column.setOrientation(LinearLayout.VERTICAL);
        column.setPadding(dp(24), dp(32), dp(24), dp(24));
        column.setBackgroundColor(Color.rgb(16, 20, 32));

        column.addView(text(getString(R.string.push_title), 24, true));
        column.addView(text(getString(R.string.push_explanation), 15, false));
        state = text("", 16, true);
        column.addView(state);
        distributor = text("", 14, false);
        column.addView(distributor);

        column.addView(button(getString(R.string.push_choose), new View.OnClickListener() {
            public void onClick(View v) {
                choose();
            }
        }));
        column.addView(button(getString(R.string.push_settings), new View.OnClickListener() {
            public void onClick(View v) {
                openSettings();
            }
        }));
        column.addView(button(getString(R.string.push_install), new View.OnClickListener() {
            public void onClick(View v) {
                open(Uri.parse(Push.NTFY_FDROID));
            }
        }));
        toggle = button("", new View.OnClickListener() {
            public void onClick(View v) {
                Push.setDisabled(NotificationsActivity.this, !Push.isDisabled(NotificationsActivity.this));
                if (!Push.isDisabled(NotificationsActivity.this)) {
                    Push.start(NotificationsActivity.this);
                }
                refresh();
            }
        });
        column.addView(toggle);
        column.addView(button(getString(R.string.push_close), new View.OnClickListener() {
            public void onClick(View v) {
                finish();
            }
        }));

        ScrollView scroll = new ScrollView(this);
        scroll.setBackgroundColor(Color.rgb(16, 20, 32));
        scroll.addView(column);
        setContentView(scroll);
    }

    @Override
    protected void onResume() {
        super.onResume();
        refresh();
    }

    private void refresh() {
        NotificationManager nm = (NotificationManager) getSystemService(Context.NOTIFICATION_SERVICE);
        String e;
        if (Push.isDisabled(this)) {
            e = getString(R.string.push_state_disabled);
        } else if (nm != null && Build.VERSION.SDK_INT >= 24 && !nm.areNotificationsEnabled()) {
            e = getString(R.string.push_state_rejected);
        } else if (Push.address(this) != null) {
            e = getString(R.string.push_state_registered);
        } else {
            String s = Push.state(this);
            if (Push.STATE_NO_SERVER.equals(s)) {
                e = getString(R.string.push_state_no_server);
            } else if (Push.STATE_NO_DISTRIBUTOR.equals(s) || UnifiedPush.getDistributors(this).isEmpty()) {
                e = getString(R.string.push_state_no_distributor);
            } else if (Push.STATE_FAILED.equals(s)) {
                e = getString(R.string.push_state_failed);
            } else {
                e = getString(R.string.push_state_unknown);
            }
        }
        state.setText(e);
        String pkg = null;
        try {
            pkg = UnifiedPush.getAckDistributor(this);
        } catch (RuntimeException ignored) {
            // no distributor
        }
        distributor.setText(pkg == null ? getString(R.string.push_no_distributor)
                : getString(R.string.push_distributor, appName(pkg)));
        toggle.setText(Push.isDisabled(this) ? R.string.push_enable : R.string.push_disable);
    }

    private String appName(String pkg) {
        try {
            PackageManager pm = getPackageManager();
            ApplicationInfo info = pm.getApplicationInfo(pkg, 0);
            return pm.getApplicationLabel(info) + " (" + pkg + ")";
        } catch (PackageManager.NameNotFoundException absent) {
            return pkg;
        }
    }

    /** The UnifiedPush distributor picker, then a fresh registration. */
    private void choose() {
        try {
            UnifiedPush.tryPickDistributor(this, ok -> {
                if (ok) {
                    Push.setDisabled(this, false);
                    Push.start(this);
                } else if (UnifiedPush.getDistributors(this).isEmpty()) {
                    Push.state(this, Push.STATE_NO_DISTRIBUTOR);
                }
                refresh();
                return kotlin.Unit.INSTANCE;
            });
        } catch (RuntimeException error) {
            refresh();
        }
    }

    private void openSettings() {
        Intent intent;
        if (Build.VERSION.SDK_INT >= 26) {
            intent = new Intent(Settings.ACTION_APP_NOTIFICATION_SETTINGS)
                    .putExtra(Settings.EXTRA_APP_PACKAGE, getPackageName());
        } else {
            intent = new Intent(Settings.ACTION_APPLICATION_DETAILS_SETTINGS, Uri.parse("package:" + getPackageName()));
        }
        try {
            startActivity(intent);
        } catch (ActivityNotFoundException ignored) {
            // settings missing: nothing to open
        }
    }

    private void open(Uri address) {
        try {
            startActivity(new Intent(Intent.ACTION_VIEW, address));
        } catch (ActivityNotFoundException ignored) {
            // no browser
        }
    }

    private int dp(int value) {
        return (int) TypedValue.applyDimension(TypedValue.COMPLEX_UNIT_DIP, value, getResources().getDisplayMetrics());
    }

    private TextView text(String content, int size, boolean bold) {
        TextView t = new TextView(this);
        t.setText(content);
        t.setTextSize(TypedValue.COMPLEX_UNIT_SP, size);
        t.setTextColor(Color.WHITE);
        if (bold) {
            t.setTypeface(t.getTypeface(), android.graphics.Typeface.BOLD);
        }
        t.setPadding(0, dp(8), 0, dp(8));
        return t;
    }

    private Button button(String label, View.OnClickListener action) {
        Button b = new Button(this);
        b.setText(label);
        b.setAllCaps(false);
        b.setGravity(Gravity.CENTER);
        b.setOnClickListener(action);
        LinearLayout.LayoutParams p = new LinearLayout.LayoutParams(LinearLayout.LayoutParams.MATCH_PARENT,
                LinearLayout.LayoutParams.WRAP_CONTENT);
        p.topMargin = dp(8);
        b.setLayoutParams(p);
        return b;
    }
}
