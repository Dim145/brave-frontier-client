package bfclient.server;

import android.content.Context;
import android.content.res.AssetManager;
import android.graphics.Bitmap;
import android.graphics.BitmapFactory;
import android.graphics.Canvas;
import android.graphics.Color;
import android.graphics.ColorFilter;
import android.graphics.LinearGradient;
import android.graphics.Paint;
import android.graphics.Path;
import android.graphics.PixelFormat;
import android.graphics.Rect;
import android.graphics.RectF;
import android.graphics.Shader;
import android.graphics.Typeface;
import android.graphics.drawable.Drawable;
import android.graphics.drawable.StateListDrawable;
import java.io.InputStream;

/**
 * Skins the server screen with the game's images and font, read at runtime from the APK's
 * assets (each user's own: this repository contains no game image). The game's textures
 * are drawn for a screen 640 wide: {@link #u} gives screen pixels per texture
 * pixel. Without one of the files, {@link #load} returns null and the screen keeps its Android style.
 */
final class GameStyle {

    static final int PALE_GOLD = Color.rgb(255, 228, 150);
    static final int GOLD = Color.rgb(214, 170, 82);
    static final int LINK_GOLD = Color.rgb(235, 195, 95);
    static final int GREY = Color.rgb(200, 200, 200);
    static final int GREEN = Color.rgb(140, 235, 110);
    static final int RED = Color.rgb(255, 150, 120);
    static final int ORANGE = Color.rgb(255, 196, 110);

    final Typeface typeface;
    final float u;
    private final Bitmap background;
    private final Bitmap base;
    private final Bitmap[] corners;     // top left, top right, bottom left, bottom right
    private final Bitmap[] edges;     // top, bottom, left, right
    private final Bitmap deco1;
    private final Bitmap deco2;
    private final Bitmap blue;
    private final Bitmap bluePressed;
    private final Bitmap red;
    private final Bitmap redPressed;
    private final Bitmap emptyBox;

    private GameStyle(AssetManager a, float u) throws Exception {
        this.u = u;
        typeface = Typeface.createFromAsset(a, "TT_RodinNTLG-EB.ttf");
        background = image(a, "download_bg.png");
        base = image(a, "sys_win_base.png");
        corners = new Bitmap[] {image(a, "sys_win_corner_lt.png"), image(a, "sys_win_corner_rt.png"),
                image(a, "sys_win_corner_lb.png"), image(a, "sys_win_corner_rb.png")};
        edges = new Bitmap[] {image(a, "sys_win_line_top.png"), image(a, "sys_win_line_bottom.png"),
                image(a, "sys_win_line_left.png"), image(a, "sys_win_line_right.png")};
        deco1 = image(a, "sys_win_deco_1.png");
        deco2 = image(a, "sys_win_deco_2.png");
        blue = image(a, "sub_s_btn1.png");
        bluePressed = image(a, "sub_s_btn2.png");
        red = image(a, "sub_sss_r_btn1.png");
        redPressed = image(a, "sub_sss_r_btn2.png");
        emptyBox = image(a, "check_box.png");
    }

    /** The style for a screen of width x height pixels, or null if a game file is missing. */
    static GameStyle load(Context context, int width, int height) {
        try {
            return new GameStyle(context.getAssets(), Math.min(width, height / 2f) / 640f);
        } catch (Throwable absent) {
            return null;
        }
    }

    private static Bitmap image(AssetManager a, String name) throws Exception {
        InputStream stream = a.open(name);
        try {
            Bitmap b = BitmapFactory.decodeStream(stream);
            if (b == null) {
                throw new IllegalStateException(name);
            }
            return b;
        } finally {
            stream.close();
        }
    }

    int px(float units) {
        return Math.round(units * u);
    }

    private static final Paint FILTER = new Paint(Paint.FILTER_BITMAP_FLAG | Paint.ANTI_ALIAS_FLAG);

    private static void drawImage(Canvas c, Bitmap b, float x0, float y0, float x1, float y1) {
        c.drawBitmap(b, null, new RectF(x0, y0, x1, y1), FILTER);
    }

    /** Screen background: download_bg (logo, beam, silhouettes) on black, centred. */
    Drawable background() {
        return new Simple() {
            @Override
            public void draw(Canvas c) {
                Rect b = getBounds();
                c.drawColor(Color.BLACK);
                RectF r = backgroundRect(b.width(), b.height());
                drawImage(c, background, r.left, r.top, r.right, r.bottom);
            }
        };
    }

    /** Bottom of the logo in the background, in pixels from the top of the screen. */
    float logoBottom(int width, int height) {
        RectF r = backgroundRect(width, height);
        return r.top + r.height() * 0.35f;
    }

    private static RectF backgroundRect(int w, int h) {
        float lf = Math.min(w, h * 640f / 1136f * 1.05f);
        float hf = lf * 1136f / 640f;
        float x = (w - lf) / 2f;
        float y = (h - hf) / 2f;
        return new RectF(x, y, x + lf, y + hf);
    }

    /** Game window: sys_win_base, corners, edges, ornaments at top left and bottom right. */
    Drawable window() {
        return new Simple() {
            private final Paint veil = new Paint(Paint.ANTI_ALIAS_FLAG);

            @Override
            public void draw(Canvas c) {
                Rect b = getBounds();
                float x0 = b.left;
                float y0 = b.top;
                float x1 = b.right;
                float y1 = b.bottom;
                float k = 18 * u;
                // sys_win_base is translucent: in the game, the window covers a darkened scene.
                // Here, a nearly opaque veil keeps the text readable over the logo or the screen.
                veil.setColor(Color.argb(235, 0, 0, 0));
                c.drawRoundRect(new RectF(x0 + 3 * u, y0 + 3 * u, x1 - 3 * u, y1 - 3 * u), 8 * u, 8 * u, veil);
                drawImage(c, base, x0 + 2 * u, y0 + 2 * u, x1 - 2 * u, y1 - 2 * u);
                drawImage(c, edges[0], x0 + k, y0, x1 - k, y0 + k);
                drawImage(c, edges[1], x0 + k, y1 - k, x1 - k, y1);
                drawImage(c, edges[2], x0, y0 + k, x0 + k, y1 - k);
                drawImage(c, edges[3], x1 - k, y0 + k, x1, y1 - k);
                drawImage(c, corners[0], x0, y0, x0 + k, y0 + k);
                drawImage(c, corners[1], x1 - k, y0, x1, y0 + k);
                drawImage(c, corners[2], x0, y1 - k, x0 + k, y1);
                drawImage(c, corners[3], x1 - k, y1 - k, x1, y1);
                drawImage(c, deco1, x0, y0, x0 + deco1.getWidth() * u, y0 + deco1.getHeight() * u);
                drawImage(c, deco2, x1 - deco2.getWidth() * u, y1 - deco2.getHeight() * u, x1, y1);
            }
        };
    }

    /** White input field with rounded corners, shaded at the top. */
    Drawable field() {
        return new Simple() {
            private final Paint p = new Paint(Paint.ANTI_ALIAS_FLAG);

            @Override
            public void draw(Canvas c) {
                RectF r = new RectF(getBounds());
                float radius = 9 * u;
                p.setShader(null);
                p.setStyle(Paint.Style.FILL);
                p.setColor(Color.WHITE);
                c.drawRoundRect(r, radius, radius, p);
                p.setShader(new LinearGradient(0, r.top, 0, r.top + 7 * u, Color.rgb(200, 200, 200), Color.WHITE,
                        Shader.TileMode.CLAMP));
                c.drawRoundRect(new RectF(r.left, r.top, r.right, r.top + 14 * u), radius, radius, p);
                p.setShader(null);
                p.setStyle(Paint.Style.STROKE);
                p.setStrokeWidth(1.5f * u);
                p.setColor(Color.rgb(140, 140, 140));
                c.drawRoundRect(r, radius, radius, p);
            }
        };
    }

    /** The game's blue (or red) button, with its pressed image. */
    Drawable button(boolean isRed) {
        StateListDrawable s = new StateListDrawable();
        s.addState(new int[] {android.R.attr.state_pressed}, stretched(isRed ? redPressed : bluePressed));
        s.addState(new int[] {}, stretched(isRed ? red : blue));
        return s;
    }

    private Drawable stretched(final Bitmap b) {
        return new Simple() {
            @Override
            public void draw(Canvas c) {
                Rect r = getBounds();
                drawImage(c, b, r.left, r.top, r.right, r.bottom);
            }
        };
    }

    /** The game's checkbox, checked with a golden stroke outlined in black. */
    Drawable checkBox() {
        final int t = px(50);
        return new Simple() {
            private final Paint p = new Paint(Paint.ANTI_ALIAS_FLAG);
            private boolean checked;

            @Override
            public boolean isStateful() {
                return true;
            }

            @Override
            protected boolean onStateChange(int[] states) {
                boolean c = false;
                for (int e : states) {
                    c |= e == android.R.attr.state_checked;
                }
                boolean changed = c != checked;
                checked = c;
                return changed;
            }

            @Override
            public int getIntrinsicWidth() {
                return t;
            }

            @Override
            public int getIntrinsicHeight() {
                return t;
            }

            @Override
            public void draw(Canvas c) {
                Rect r = getBounds();
                drawImage(c, emptyBox, r.left, r.top, r.right, r.bottom);
                if (!checked) {
                    return;
                }
                float k = r.width() / 84f;
                Path path = new Path();
                path.moveTo(r.left + 18 * k, r.top + 44 * k);
                path.lineTo(r.left + 36 * k, r.top + 62 * k);
                path.lineTo(r.left + 68 * k, r.top + 20 * k);
                p.setStyle(Paint.Style.STROKE);
                p.setStrokeCap(Paint.Cap.ROUND);
                p.setStrokeJoin(Paint.Join.ROUND);
                p.setStrokeWidth(12 * k);
                p.setColor(Color.rgb(40, 25, 5));
                c.drawPath(path, p);
                p.setStrokeWidth(6 * k);
                p.setColor(Color.rgb(255, 210, 70));
                c.drawPath(path, p);
            }
        };
    }

    /** Small golden triangle of the advanced options: pointing right (closed) or down. */
    Drawable arrow(final boolean open) {
        final int t = px(16);
        return new Simple() {
            private final Paint p = new Paint(Paint.ANTI_ALIAS_FLAG);

            @Override
            public int getIntrinsicWidth() {
                return t;
            }

            @Override
            public int getIntrinsicHeight() {
                return t;
            }

            @Override
            public void draw(Canvas c) {
                Rect r = getBounds();
                Path path = new Path();
                if (open) {
                    path.moveTo(r.left, r.top + r.height() * 0.2f);
                    path.lineTo(r.right, r.top + r.height() * 0.2f);
                    path.lineTo(r.centerX(), r.bottom - r.height() * 0.1f);
                } else {
                    path.moveTo(r.left + r.width() * 0.15f, r.top);
                    path.lineTo(r.right, r.centerY());
                    path.lineTo(r.left + r.width() * 0.15f, r.bottom);
                }
                path.close();
                p.setStyle(Paint.Style.FILL);
                p.setColor(LINK_GOLD);
                c.drawPath(path, p);
            }
        };
    }

    /** Drawable without adjustable transparency: only draw() changes. */
    private abstract static class Simple extends Drawable {
        @Override
        public void setAlpha(int alpha) {
        }

        @Override
        public void setColorFilter(ColorFilter filter) {
        }

        @Override
        public int getOpacity() {
            return PixelFormat.TRANSLUCENT;
        }
    }
}
