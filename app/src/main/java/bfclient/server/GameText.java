package bfclient.server;

import android.content.Context;
import android.content.res.ColorStateList;
import android.graphics.Canvas;
import android.graphics.Color;
import android.graphics.Paint;
import android.graphics.Typeface;
import android.util.TypedValue;
import android.widget.TextView;

/** Text in the game's manner: a solid colour outlined in black. */
final class GameText extends TextView {

    private final float outline;
    private boolean drawing;

    GameText(Context context, Typeface typeface, float sizePx, int color, float outlinePx) {
        super(context);
        setTypeface(typeface);
        setTextSize(TypedValue.COMPLEX_UNIT_PX, sizePx);
        setTextColor(color);
        setIncludeFontPadding(false);
        outline = outlinePx;
    }

    @Override
    public void invalidate() {
        // setTextColor, called in onDraw for the outline, invalidates the view: without this guard, the
        // view would redraw itself endlessly.
        if (!drawing) {
            super.invalidate();
        }
    }

    @Override
    protected void onDraw(Canvas canvas) {
        if (outline <= 0) {
            super.onDraw(canvas);
            return;
        }
        drawing = true;
        ColorStateList colors = getTextColors();
        Paint p = getPaint();
        p.setStyle(Paint.Style.STROKE);
        p.setStrokeJoin(Paint.Join.ROUND);
        p.setStrokeWidth(outline * 2);
        setTextColor(Color.BLACK);
        super.onDraw(canvas);
        p.setStyle(Paint.Style.FILL);
        setTextColor(colors);
        super.onDraw(canvas);
        drawing = false;
    }
}
