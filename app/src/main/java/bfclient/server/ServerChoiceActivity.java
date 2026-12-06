package bfclient.server;

import android.app.Activity;
import android.app.AlertDialog;
import android.app.Dialog;
import android.content.Context;
import android.content.Intent;
import android.content.pm.ShortcutInfo;
import android.content.pm.ShortcutManager;
import android.graphics.Color;
import android.graphics.Rect;
import android.graphics.drawable.ColorDrawable;
import android.graphics.drawable.Icon;
import android.os.Build;
import android.os.Bundle;
import android.text.InputType;
import android.util.DisplayMetrics;
import android.util.TypedValue;
import android.view.Gravity;
import android.view.View;
import android.view.ViewGroup;
import android.view.Window;
import android.view.WindowInsets;
import android.view.WindowManager;
import android.widget.Button;
import android.widget.CheckBox;
import android.widget.EditText;
import android.widget.FrameLayout;
import android.widget.LinearLayout;
import android.widget.ScrollView;
import android.widget.TextView;
import java.io.File;
import java.io.InputStream;
import java.net.HttpURLConnection;
import java.net.URL;
import java.util.Collections;
import javax.net.ssl.HttpsURLConnection;
import sg.gumi.bravefrontier.BraveFrontier;
import sg.gumi.bravefrontier.BuildConfig;
import sg.gumi.bravefrontier.R;
import bfclient.mod.Mod;

/**
 * First screen of the client: the server address. On first launch, the player enters it, can
 * test it, then plays; afterwards, the screen goes straight to the game. The "Change
 * server" shortcut (long press on the icon, with "Notifications", see bfclient.push) reopens it: changing server (another host) clears the
 * local game data, the account staying on the old server. Clearing runs on a separate
 * thread; if the game is already running in the process, it waits for the next cold start, before
 * libgame.so is loaded, so that the game rewrites nothing while it is being cleared.
 *
 * The screen takes the game's style (background, window, buttons and font read from the APK assets,
 * see {@link GameStyle}); without these files, it keeps a plain Android style.
 */
public final class ServerChoiceActivity extends Activity {

    static final String EXTRA_CHANGE = "bfclient.change";
    /**
     * The extra of the "Change server" shortcut published by builds older than 2026-12-06: a shortcut
     * pinned then, or a task of recent apps started from it, can still bring it.
     */
    private static final String EXTRA_CHANGE_OLD = "bfclient.changer";
    /**
     * Set by BraveFrontier when it was started without going through this screen (link, notification,
     * recent apps) while no server was chosen or an erase was pending. Only read in the same process
     * that set it (with the game loaded), so never from an intent of an older build.
     */
    public static final String EXTRA_REDIRECTED = "bfclient.redirected";
    private static final String SHORTCUT = "change-server";
    /**
     * The id of the same shortcut in builds older than 2026-12-06. Once pinned, a shortcut keeps its id:
     * a pinned copy of the old one gets the current label and intent ({@link #publishShortcuts}).
     */
    private static final String SHORTCUT_OLD = "changer-serveur";

    private EditText addressField;
    private CheckBox httpsBox;
    private EditText caField;
    private EditText filesField;
    private TextView state;
    private boolean changing;
    private GameStyle style;
    /** True during a clear or after "Play": the buttons no longer do anything. */
    private boolean busy;
    /** Number of the last test started: the result of an older test is ignored. */
    private int attempt;

    private static final int NEUTRAL = 0;
    private static final int SUCCESS = 1;
    private static final int FAILURE = 2;

    @Override
    protected void onCreate(Bundle savedState) {
        super.onCreate(savedState);
        Server.load(this);
        changing = getIntent().getBooleanExtra(EXTRA_CHANGE, false)
                || getIntent().getBooleanExtra(EXTRA_CHANGE_OLD, false);
        if (Server.isErasePending(this) && Mod.isGameLoaded()
                && getIntent().getBooleanExtra(EXTRA_REDIRECTED, false)) {
            // The game activity was started directly: libgame.so is already loaded in this process
            // with the old server's preferences possibly in memory, so the erase needs a cold start.
            int[] size = screenSize();
            style = GameStyle.load(this, size[0], size[1]);
            busy = true;
            confirm(getString(R.string.server_restart), getString(android.R.string.ok), null, quit());
            return;
        }
        if (Server.isErasePending(this) && !Mod.isGameLoaded()) {
            eraseThen(new Runnable() {
                public void run() {
                    Server.setErasePending(ServerChoiceActivity.this, false);
                    start();
                }
            });
            return;
        }
        start();
    }

    /**
     * Clears the game data on a separate thread (1 to 2 GB of files: too long for the
     * UI thread), a message on screen, then runs next on the UI thread.
     */
    private void eraseThen(final Runnable next) {
        busy = true;
        TextView waitView = new TextView(this);
        waitView.setText(R.string.server_erasing);
        waitView.setTextSize(TypedValue.COMPLEX_UNIT_SP, 18);
        waitView.setTextColor(Color.WHITE);
        waitView.setBackgroundColor(Color.BLACK);
        waitView.setGravity(Gravity.CENTER);
        waitView.setPadding(48, 48, 48, 48);
        setContentView(waitView);
        final Context application = getApplicationContext();
        new Thread(new Runnable() {
            public void run() {
                eraseGameData(application);
                runOnUiThread(new Runnable() {
                    public void run() {
                        busy = false;
                        if (!isFinishing() && !isDestroyed()) {
                            next.run();
                        }
                    }
                });
            }
        }, "bfclient-erase").start();
    }

    private void start() {
        // At each start, the game's included: the labels follow the phone's current language.
        publishShortcuts();
        if (Server.isChosen() && !changing) {
            if (!isTaskRoot()) {
                finish(); // the game is already running: the launcher brings its task back
                return;
            }
            launchGame();
            return;
        }
        int[] size = screenSize();
        style = GameStyle.load(this, size[0], size[1]);
        if (style != null) {
            buildGameScreen(size[0], size[1]);
        } else {
            buildScreen();
        }
    }

    private int[] screenSize() {
        if (Build.VERSION.SDK_INT >= 30) {
            Rect b = getWindowManager().getCurrentWindowMetrics().getBounds();
            return new int[] {b.width(), b.height()};
        }
        DisplayMetrics m = new DisplayMetrics();
        getWindowManager().getDefaultDisplay().getRealMetrics(m);
        return new int[] {m.widthPixels, m.heightPixels};
    }

    private void launchGame() {
        // If the game is already running in this task, bring it back rather than create a second instance.
        startActivity(new Intent(this, BraveFrontier.class).addFlags(Intent.FLAG_ACTIVITY_REORDER_TO_FRONT));
        finish();
    }

    /**
     * The launcher shortcuts "Change server" and "Notifications", published again at each start: a
     * shortcut keeps the label of its last publication, also once pinned on the home screen, so the
     * labels follow the phone's language from the next start on.
     *
     * The launcher starts a shortcut's intent with FLAG_ACTIVITY_NEW_TASK only. When the game's task
     * exists, Android brings it to the front, and adds the activity on top of it only if the task was
     * not itself started by an intent equal to this one (extras do not count): from the shortcut,
     * the second time, only the game came back. FLAG_ACTIVITY_CLEAR_TOP makes Android look for this
     * screen in the task instead: it is never there (it finishes when the game starts), so it is
     * always added on top of the game.
     */
    private void publishShortcuts() {
        if (Build.VERSION.SDK_INT < 25) {
            return;
        }
        try {
            ShortcutManager manager = getSystemService(ShortcutManager.class);
            ShortcutInfo shortcut = changeServerShortcut(SHORTCUT);
            // Second shortcut: the push notifications screen (bfclient.push).
            ShortcutInfo notifications = new ShortcutInfo.Builder(this, "notifications")
                    .setShortLabel(getString(R.string.push_shortcut))
                    .setIcon(Icon.createWithResource(this, R.mipmap.ic_launcher))
                    .setIntent(new Intent(this, bfclient.push.NotificationsActivity.class).setAction(Intent.ACTION_VIEW))
                    .build();
            manager.setDynamicShortcuts(java.util.Arrays.asList(shortcut, notifications));
            for (ShortcutInfo pinned : manager.getPinnedShortcuts()) {
                if (SHORTCUT_OLD.equals(pinned.getId())) {
                    manager.updateShortcuts(java.util.Collections.singletonList(changeServerShortcut(SHORTCUT_OLD)));
                }
            }
        } catch (RuntimeException ignored) {
            // a launcher without shortcuts, or the rate limit of the shortcut service: no consequence
        }
    }

    private ShortcutInfo changeServerShortcut(String id) {
        Intent intent = new Intent(this, ServerChoiceActivity.class)
                .setAction(Intent.ACTION_VIEW)
                .addFlags(Intent.FLAG_ACTIVITY_CLEAR_TOP)
                .putExtra(EXTRA_CHANGE, true);
        return new ShortcutInfo.Builder(this, id)
                .setShortLabel(getString(R.string.server_shortcut))
                .setIcon(Icon.createWithResource(this, R.mipmap.ic_launcher))
                .setIntent(intent)
                .build();
    }

    private int dp(int value) {
        return (int) TypedValue.applyDimension(TypedValue.COMPLEX_UNIT_DIP, value, getResources().getDisplayMetrics());
    }

    private TextView text(String content, int size) {
        TextView t = new TextView(this);
        t.setText(content);
        t.setTextSize(TypedValue.COMPLEX_UNIT_SP, size);
        t.setTextColor(Color.WHITE);
        t.setPadding(0, dp(6), 0, dp(6));
        return t;
    }

    private void buildScreen() {
        LinearLayout column = new LinearLayout(this);
        column.setOrientation(LinearLayout.VERTICAL);
        column.setPadding(dp(24), dp(48), dp(24), dp(24));

        column.addView(text(getString(R.string.server_title), 24));
        column.addView(text(getString(R.string.server_explanation), 15));

        addressField = new EditText(this);
        addressField.setSingleLine(true);
        addressField.setInputType(InputType.TYPE_CLASS_TEXT | InputType.TYPE_TEXT_VARIATION_URI);
        addressField.setHint(R.string.server_example);
        addressField.setTextColor(Color.WHITE);
        addressField.setHintTextColor(Color.GRAY);
        column.addView(addressField);

        httpsBox = new CheckBox(this);
        httpsBox.setText(R.string.server_https);
        httpsBox.setTextColor(Color.WHITE);
        column.addView(httpsBox);

        final TextView advanced = text(getString(R.string.server_advanced), 15);
        advanced.setTextColor(Color.rgb(0x9a, 0xc8, 0xff));
        column.addView(advanced);
        caField = new EditText(this);
        caField.setHint(R.string.server_ca);
        caField.setTextColor(Color.WHITE);
        caField.setHintTextColor(Color.GRAY);
        caField.setTextSize(TypedValue.COMPLEX_UNIT_SP, 11);
        caField.setInputType(InputType.TYPE_CLASS_TEXT | InputType.TYPE_TEXT_FLAG_MULTI_LINE
                | InputType.TYPE_TEXT_FLAG_NO_SUGGESTIONS);
        caField.setMinLines(3);
        caField.setVisibility(View.GONE);
        column.addView(caField);
        filesField = new EditText(this);
        filesField.setSingleLine(true);
        filesField.setInputType(InputType.TYPE_CLASS_TEXT | InputType.TYPE_TEXT_VARIATION_URI);
        filesField.setHint(R.string.server_files);
        filesField.setTextColor(Color.WHITE);
        filesField.setHintTextColor(Color.GRAY);
        filesField.setVisibility(View.GONE);
        column.addView(filesField);
        advanced.setOnClickListener(new View.OnClickListener() {
            public void onClick(View v) {
                int visible = caField.getVisibility() == View.GONE ? View.VISIBLE : View.GONE;
                caField.setVisibility(visible);
                filesField.setVisibility(visible);
            }
        });

        LinearLayout buttons = new LinearLayout(this);
        buttons.setOrientation(LinearLayout.HORIZONTAL);
        buttons.setGravity(Gravity.END);
        Button testButton = new Button(this);
        testButton.setText(R.string.server_test);
        Button playButton = new Button(this);
        playButton.setText(R.string.server_play);
        buttons.addView(testButton);
        buttons.addView(playButton);
        column.addView(buttons);

        state = text("", 14);
        column.addView(state);

        if (changing) {
            column.addView(text(getString(R.string.server_warning), 13));
            if (Server.isChosen()) {
                addressField.setText(Server.address());
                httpsBox.setChecked(Server.https());
                if (Server.ca() != null || Server.enteredFiles() != null) {
                    caField.setText(Server.ca());
                    filesField.setText(Server.enteredFiles());
                    caField.setVisibility(View.VISIBLE);
                    filesField.setVisibility(View.VISIBLE);
                }
            }
        }

        testButton.setOnClickListener(new View.OnClickListener() {
            public void onClick(View v) {
                test();
            }
        });
        playButton.setOnClickListener(new View.OnClickListener() {
            public void onClick(View v) {
                play();
            }
        });

        ScrollView scroll = new ScrollView(this);
        scroll.setBackgroundColor(Color.rgb(0x10, 0x14, 0x24));
        scroll.addView(column);
        setContentView(scroll);
    }

    // --- Screen in the game's style --------------------------------------------------------------------

    /** Text outlined in black, size in texture units (screen 640 wide). */
    private GameText gameText(String content, float size, int color) {
        GameText t = new GameText(this, style.typeface, size * style.u, color, style.u * (size >= 28 ? 2.4f : 1.8f));
        t.setText(content);
        return t;
    }

    private TextView gameButton(String label, boolean red) {
        GameText b = gameText(label, 29, Color.WHITE);
        b.setBackground(style.button(red));
        b.setGravity(Gravity.CENTER);
        b.setClickable(true);
        b.setFocusable(true);
        return b;
    }

    private EditText gameField(int hint, int type, boolean singleLine) {
        EditText e = new EditText(this);
        e.setBackground(style.field());
        e.setTypeface(style.typeface);
        e.setTextSize(TypedValue.COMPLEX_UNIT_PX, 22 * style.u);
        e.setTextColor(Color.rgb(20, 20, 20));
        e.setHintTextColor(Color.rgb(150, 150, 150));
        e.setHint(hint);
        e.setInputType(type);
        e.setSingleLine(singleLine);
        e.setPadding(style.px(18), style.px(10), style.px(18), style.px(10));
        return e;
    }

    private LinearLayout.LayoutParams fullWidth(int topMargin) {
        LinearLayout.LayoutParams lp = new LinearLayout.LayoutParams(ViewGroup.LayoutParams.MATCH_PARENT,
                ViewGroup.LayoutParams.WRAP_CONTENT);
        lp.topMargin = style.px(topMargin);
        return lp;
    }

    private LinearLayout.LayoutParams field(int topMargin, boolean fixedHeight) {
        LinearLayout.LayoutParams lp = new LinearLayout.LayoutParams(ViewGroup.LayoutParams.MATCH_PARENT,
                fixedHeight ? style.px(54) : ViewGroup.LayoutParams.WRAP_CONTENT);
        lp.topMargin = style.px(topMargin);
        return lp;
    }

    private void buildGameScreen(int screenWidth, int screenHeight) {
        final GameStyle s = style;
        int width = Math.min(screenWidth - s.px(20), s.px(557));

        LinearLayout panel = new LinearLayout(this);
        panel.setOrientation(LinearLayout.VERTICAL);
        panel.setBackground(s.window());
        panel.setPadding(s.px(32), s.px(24), s.px(32), s.px(32));

        GameText title = gameText(getString(R.string.server_title), 34, GameStyle.PALE_GOLD);
        title.setGravity(Gravity.CENTER_HORIZONTAL);
        panel.addView(title, fullWidth(0));
        View divider = new View(this);
        divider.setBackgroundColor(GameStyle.GOLD);
        LinearLayout.LayoutParams lf = new LinearLayout.LayoutParams(ViewGroup.LayoutParams.MATCH_PARENT,
                Math.max(2, s.px(1.5f)));
        lf.setMargins(s.px(22), s.px(14), s.px(22), 0);
        panel.addView(divider, lf);

        panel.addView(gameText(getString(R.string.server_address), 23, Color.WHITE), fullWidth(18));
        addressField = gameField(R.string.server_example, InputType.TYPE_CLASS_TEXT | InputType.TYPE_TEXT_VARIATION_URI, true);
        panel.addView(addressField, field(10, true));

        httpsBox = new CheckBox(this);
        httpsBox.setButtonDrawable(s.checkBox());
        httpsBox.setText(R.string.server_https);
        httpsBox.setTypeface(s.typeface);
        httpsBox.setTextSize(TypedValue.COMPLEX_UNIT_PX, 23 * s.u);
        httpsBox.setTextColor(Color.WHITE);
        httpsBox.setShadowLayer(s.u * 2.5f, 0, 0, Color.BLACK);
        httpsBox.setPadding(s.px(14), 0, 0, 0);
        panel.addView(httpsBox, fullWidth(18));

        final GameText advanced = gameText(getString(R.string.server_advanced), 21, GameStyle.LINK_GOLD);
        advanced.setCompoundDrawablesRelativeWithIntrinsicBounds(s.arrow(false), null, null, null);
        advanced.setCompoundDrawablePadding(s.px(10));
        advanced.setPadding(0, s.px(8), 0, s.px(8));
        panel.addView(advanced, fullWidth(10));

        final LinearLayout advancedBlock = new LinearLayout(this);
        advancedBlock.setOrientation(LinearLayout.VERTICAL);
        advancedBlock.setVisibility(View.GONE);
        advancedBlock.addView(gameText(getString(R.string.server_files_title), 21, Color.WHITE), fullWidth(6));
        filesField = gameField(R.string.server_files_hint,
                InputType.TYPE_CLASS_TEXT | InputType.TYPE_TEXT_VARIATION_URI, true);
        advancedBlock.addView(filesField, field(8, true));
        advancedBlock.addView(gameText(getString(R.string.server_ca_title), 21, Color.WHITE), fullWidth(16));
        caField = gameField(R.string.server_ca_hint, InputType.TYPE_CLASS_TEXT | InputType.TYPE_TEXT_FLAG_MULTI_LINE
                | InputType.TYPE_TEXT_FLAG_NO_SUGGESTIONS, false);
        caField.setTextSize(TypedValue.COMPLEX_UNIT_PX, 15 * s.u);
        caField.setMinLines(3);
        caField.setGravity(Gravity.TOP | Gravity.START);
        advancedBlock.addView(caField, field(8, false));
        panel.addView(advancedBlock, fullWidth(0));
        advanced.setOnClickListener(new View.OnClickListener() {
            public void onClick(View v) {
                boolean open = advancedBlock.getVisibility() == View.GONE;
                advancedBlock.setVisibility(open ? View.VISIBLE : View.GONE);
                advanced.setCompoundDrawablesRelativeWithIntrinsicBounds(s.arrow(open), null, null, null);
            }
        });

        if (changing) {
            panel.addView(gameText(getString(R.string.server_warning), 19, GameStyle.ORANGE), fullWidth(16));
            if (Server.isChosen()) {
                addressField.setText(Server.address());
                httpsBox.setChecked(Server.https());
                if (Server.ca() != null || Server.enteredFiles() != null) {
                    caField.setText(Server.ca());
                    filesField.setText(Server.enteredFiles());
                    advancedBlock.setVisibility(View.VISIBLE);
                    advanced.setCompoundDrawablesRelativeWithIntrinsicBounds(s.arrow(true), null, null, null);
                }
            }
        }

        state = gameText("", 20, GameStyle.GREY);
        state.setGravity(Gravity.CENTER_HORIZONTAL);
        panel.addView(state, fullWidth(16));

        LinearLayout buttons = new LinearLayout(this);
        buttons.setOrientation(LinearLayout.HORIZONTAL);
        TextView testButton = gameButton(getString(R.string.server_test), false);
        TextView playButton = gameButton(getString(R.string.server_play), false);
        LinearLayout.LayoutParams lt = new LinearLayout.LayoutParams(0, s.px(71), 1);
        lt.setMarginEnd(s.px(22));
        buttons.addView(testButton, lt);
        buttons.addView(playButton, new LinearLayout.LayoutParams(0, s.px(71), 1));
        panel.addView(buttons, fullWidth(16));
        testButton.setOnClickListener(new View.OnClickListener() {
            public void onClick(View v) {
                test();
            }
        });
        playButton.setOnClickListener(new View.OnClickListener() {
            public void onClick(View v) {
                play();
            }
        });

        GameText footer = gameText(getString(R.string.server_footer, BuildConfig.VERSION_NAME), 16, Color.WHITE);
        footer.setGravity(Gravity.CENTER_HORIZONTAL);

        View spacer = new View(this);
        final GameColumn column = new GameColumn(this, s, spacer, panel, footer, screenWidth, screenHeight);
        column.addView(spacer, new LinearLayout.LayoutParams(1, 0));
        column.addView(panel, new LinearLayout.LayoutParams(width, ViewGroup.LayoutParams.WRAP_CONTENT));
        column.addView(new View(this), new LinearLayout.LayoutParams(1, 0, 1));
        LinearLayout.LayoutParams lpFooter = new LinearLayout.LayoutParams(ViewGroup.LayoutParams.MATCH_PARENT,
                ViewGroup.LayoutParams.WRAP_CONTENT);
        lpFooter.setMargins(s.px(10), s.px(24), s.px(10), s.px(20));
        column.addView(footer, lpFooter);

        final ScrollView scroll = new ScrollView(this);
        scroll.setFillViewport(true);
        scroll.setClipToPadding(false);
        scroll.addView(column);
        FrameLayout root = new FrameLayout(this);
        root.setBackground(s.background());
        root.addView(scroll);

        // Full screen under the system bars (enforced by Android 15); the margins follow the bars
        // and the keyboard.
        Window w = getWindow();
        w.setStatusBarColor(Color.TRANSPARENT);
        w.setNavigationBarColor(Color.TRANSPARENT);
        if (Build.VERSION.SDK_INT >= 30) {
            w.setDecorFitsSystemWindows(false);
        } else {
            w.setSoftInputMode(WindowManager.LayoutParams.SOFT_INPUT_ADJUST_RESIZE);
            w.getDecorView().setSystemUiVisibility(View.SYSTEM_UI_FLAG_LAYOUT_STABLE
                    | View.SYSTEM_UI_FLAG_LAYOUT_FULLSCREEN | View.SYSTEM_UI_FLAG_LAYOUT_HIDE_NAVIGATION);
        }
        root.setOnApplyWindowInsetsListener(new View.OnApplyWindowInsetsListener() {
            public WindowInsets onApplyWindowInsets(View v, WindowInsets insets) {
                int top;
                int bottom;
                if (Build.VERSION.SDK_INT >= 30) {
                    android.graphics.Insets bars = insets.getInsets(WindowInsets.Type.systemBars()
                            | WindowInsets.Type.displayCutout());
                    android.graphics.Insets keyboard = insets.getInsets(WindowInsets.Type.ime());
                    top = bars.top;
                    bottom = Math.max(bars.bottom, keyboard.bottom);
                } else {
                    top = insets.getSystemWindowInsetTop();
                    bottom = insets.getSystemWindowInsetBottom();
                }
                scroll.setPadding(0, top, 0, bottom);
                column.insets(top, bottom);
                return insets;
            }
        });
        setContentView(root);
    }

    /**
     * Column of the screen in the game's style: the window sits below the background logo, and moves up
     * (until it covers it) when it no longer fits, for example when the keyboard opens.
     */
    private static final class GameColumn extends LinearLayout {
        private final GameStyle style;
        private final View spacer;
        private final View panel;
        private final View footer;
        private final int screenWidth;
        private final int screenHeight;
        private int top;
        private int bottom;

        GameColumn(Context context, GameStyle style, View spacer, View panel, View footer, int screenWidth,
                int screenHeight) {
            super(context);
            setOrientation(VERTICAL);
            setGravity(Gravity.CENTER_HORIZONTAL);
            this.style = style;
            this.spacer = spacer;
            this.panel = panel;
            this.footer = footer;
            this.screenWidth = screenWidth;
            this.screenHeight = screenHeight;
        }

        void insets(int top, int bottom) {
            this.top = top;
            this.bottom = bottom;
            requestLayout();
        }

        @Override
        protected void onMeasure(int width, int height) {
            panel.measure(MeasureSpec.makeMeasureSpec(panel.getLayoutParams().width, MeasureSpec.EXACTLY),
                    MeasureSpec.makeMeasureSpec(0, MeasureSpec.UNSPECIFIED));
            footer.measure(MeasureSpec.makeMeasureSpec(screenWidth, MeasureSpec.AT_MOST),
                    MeasureSpec.makeMeasureSpec(0, MeasureSpec.UNSPECIFIED));
            int ideal = Math.round(style.logoBottom(screenWidth, screenHeight)) + style.px(47) - top;
            int room = screenHeight - top - bottom - panel.getMeasuredHeight() - footer.getMeasuredHeight()
                    - style.px(50);
            spacer.getLayoutParams().height = Math.max(style.px(12), Math.min(ideal, room));
            super.onMeasure(width, height);
        }
    }

    /** Message below the fields; in the game's style, in green (success) or orange (failure). */
    private void showState(String message, int kind) {
        state.setText(message);
        if (style != null) {
            state.setTextColor(kind == SUCCESS ? GameStyle.GREEN : kind == FAILURE ? GameStyle.RED : GameStyle.GREY);
        }
    }

    private Server.Input input() {
        Server.Input s = Server.read(addressField.getText().toString(), httpsBox.isChecked());
        if (s == null) {
            showState(getString(R.string.server_invalid), FAILURE);
        } else {
            httpsBox.setChecked(s.https);
            addressField.setText(s.address);
        }
        return s;
    }

    private String ca() {
        String c = caField.getText().toString().trim();
        return c.isEmpty() ? null : c;
    }

    /**
     * Entered files: "https://host[:port]", "host[:port]" (HTTP), null if empty, "" if invalid
     * or in HTTPS while the server is in HTTP or has its own CA.
     */
    private String files(boolean apiHttps, boolean withCa) {
        return Server.filesSetting(filesField.getText().toString(), apiHttps, withCa);
    }

    /** Queries /dls, the game's first request: 200 expected. */
    private void test() {
        if (busy) {
            return;
        }
        final Server.Input s = input();
        if (s == null) {
            return;
        }
        final String pem = ca(); // read on the UI thread
        if (pem != null && Server.readCa(pem) == null) {
            showState(getString(R.string.server_ca_invalid), FAILURE);
            return;
        }
        final int number = ++attempt;
        showState(getString(R.string.server_attempt), NEUTRAL);
        new Thread(new Runnable() {
            public void run() {
                String result;
                int kind = FAILURE;
                HttpURLConnection connection = null;
                try {
                    connection = (HttpURLConnection) new URL(s.url("/dls")).openConnection();
                    if (pem != null && connection instanceof HttpsURLConnection) {
                        ((HttpsURLConnection) connection).setSSLSocketFactory(Server.socketFactory(pem));
                    }
                    connection.setConnectTimeout(8000);
                    connection.setReadTimeout(8000);
                    int code = connection.getResponseCode();
                    InputStream stream = code < 400 ? connection.getInputStream() : connection.getErrorStream();
                    if (stream != null) {
                        stream.close();
                    }
                    result = code == 200 ? getString(R.string.server_ok) : getString(R.string.server_code, code);
                    kind = code == 200 ? SUCCESS : FAILURE;
                } catch (Exception error) {
                    result = getString(R.string.server_failure, String.valueOf(error.getMessage()));
                } finally {
                    if (connection != null) {
                        connection.disconnect();
                    }
                }
                final String message = (kind == SUCCESS && style != null ? "✓ " : "") + result;
                final int finalKind = kind;
                runOnUiThread(new Runnable() {
                    public void run() {
                        if (number == attempt) {
                            showState(message, finalKind);
                        }
                    }
                });
            }
        }).start();
    }

    private void play() {
        if (busy) {
            return;
        }
        final Server.Input s = input();
        if (s == null) {
            return;
        }
        final String ca = ca();
        if (ca != null && Server.readCa(ca) == null) {
            showState(getString(R.string.server_ca_invalid), FAILURE);
            return;
        }
        final String files = files(s.https, ca != null);
        if ("".equals(files)) {
            showState(getString(R.string.server_files_invalid), FAILURE);
            return;
        }
        // Another host is another server: its data is not this data. The same host with another
        // port or another scheme (HTTPS behind a proxy) stays the same server: we keep
        // the data, including the device's account.
        boolean other = Server.isChosen() && !Server.host(s.address).equals(Server.host(Server.address()));
        if (!other) {
            Server.save(this, s.address, s.https, ca, files);
            complete();
            return;
        }
        confirm(getString(R.string.server_confirmation), getString(R.string.server_change),
                getString(R.string.server_cancel), new Runnable() {
                    public void run() {
                        Server.save(ServerChoiceActivity.this, s.address, s.https, ca, files);
                        if (Mod.isGameLoaded()) {
                            // The game is running in this process: clear at the next cold start.
                            Server.setErasePending(ServerChoiceActivity.this, true);
                            complete();
                        } else {
                            eraseThen(new Runnable() {
                                public void run() {
                                    complete();
                                }
                            });
                        }
                    }
                });
    }

    /**
     * Launches the game; if libgame.so is already loaded with a setting other than the saved one
     * (compared with what the mod really applied), a restart is needed.
     */
    private void complete() {
        if (!Mod.isGameLoaded() || Mod.isSettingApplied(Server.address(), Server.https(), Server.ca(), Server.files())) {
            busy = true;
            launchGame();
            return;
        }
        busy = true;
        confirm(getString(R.string.server_restart), getString(android.R.string.ok), null, quit());
    }

    /** Closes the game's process: the next start is a cold start. */
    private Runnable quit() {
        return new Runnable() {
            public void run() {
                finishAffinity();
                System.exit(0);
            }
        };
    }

    /** Confirmation window, in the game's style if possible; without "no", it only closes with "yes". */
    private void confirm(String message, String yes, String no, final Runnable ifYes) {
        if (style == null) {
            AlertDialog.Builder b = new AlertDialog.Builder(this)
                    .setMessage(message)
                    .setCancelable(no != null)
                    .setPositiveButton(android.R.string.ok, new android.content.DialogInterface.OnClickListener() {
                        public void onClick(android.content.DialogInterface d, int which) {
                            ifYes.run();
                        }
                    });
            if (no != null) {
                b.setNegativeButton(android.R.string.cancel, null);
            }
            b.show();
            return;
        }
        final Dialog d = new Dialog(this);
        d.requestWindowFeature(Window.FEATURE_NO_TITLE);
        LinearLayout panel = new LinearLayout(this);
        panel.setOrientation(LinearLayout.VERTICAL);
        panel.setBackground(style.window());
        panel.setPadding(style.px(32), style.px(30), style.px(32), style.px(30));
        panel.addView(gameText(message, 22, Color.WHITE), fullWidth(0));
        LinearLayout buttons = new LinearLayout(this);
        buttons.setOrientation(LinearLayout.HORIZONTAL);
        if (no != null) {
            TextView cancel = gameButton(no, true);
            cancel.setOnClickListener(new View.OnClickListener() {
                public void onClick(View v) {
                    d.dismiss();
                }
            });
            LinearLayout.LayoutParams lp = new LinearLayout.LayoutParams(0, style.px(71), 1);
            lp.setMarginEnd(style.px(18));
            buttons.addView(cancel, lp);
        }
        TextView okButton = gameButton(yes, false);
        okButton.setOnClickListener(new View.OnClickListener() {
            public void onClick(View v) {
                d.dismiss();
                ifYes.run();
            }
        });
        buttons.addView(okButton, new LinearLayout.LayoutParams(0, style.px(71), 1));
        panel.addView(buttons, fullWidth(28));
        d.setContentView(panel);
        d.setCancelable(no != null);
        Window w = d.getWindow();
        w.setBackgroundDrawable(new ColorDrawable(Color.TRANSPARENT));
        d.show();
        int[] size = screenSize();
        w.setLayout(Math.min(size[0] - style.px(20), style.px(557)), ViewGroup.LayoutParams.WRAP_CONTENT);
        w.setDimAmount(0.6f);
    }

    /**
     * This device's game data: files, caches, databases, preferences (except the server choice), and
     * the app_* directories of Context.getDir: app_webview (cookies, local storage and cache of the
     * previous server's pages) and app_textures among them. Runs before libgame.so and the WebView are
     * loaded in the process (cold start), so nothing has them open.
     */
    static void eraseGameData(Context context) {
        // First, while the UnifiedPush connector's own preferences still exist.
        bfclient.push.Push.forget(context);
        clearFolder(context.getFilesDir());
        clearFolder(context.getCacheDir());
        clearFolder(context.getDatabasePath("x").getParentFile());
        File external = context.getExternalFilesDir(null);
        if (external != null) {
            clearFolder(external);
        }
        File[] dirs = new File(context.getApplicationInfo().dataDir).listFiles();
        if (dirs != null) {
            for (File d : dirs) {
                if (d.isDirectory() && d.getName().startsWith("app_")) {
                    delete(d);
                }
            }
        }
        File prefs = new File(context.getApplicationInfo().dataDir, "shared_prefs");
        File[] files = prefs.listFiles();
        if (files != null) {
            for (File f : files) {
                if (!f.getName().equals(Server.PREFERENCES + ".xml")) {
                    delete(f);
                }
            }
        }
    }

    private static void clearFolder(File folder) {
        File[] content = folder == null ? null : folder.listFiles();
        if (content != null) {
            for (File f : content) {
                delete(f);
            }
        }
    }

    private static void delete(File f) {
        if (f.isDirectory()) {
            clearFolder(f);
        }
        f.delete();
    }
}
