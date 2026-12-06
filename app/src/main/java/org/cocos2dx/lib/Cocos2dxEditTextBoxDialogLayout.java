package org.cocos2dx.lib;

import android.app.Dialog;
import android.content.Context;
import android.view.KeyEvent;
import android.widget.LinearLayout;

// Root of Cocos2dxEditTextBoxDialog: sees the Back key before the keyboard.
public class Cocos2dxEditTextBoxDialogLayout extends LinearLayout {
	Dialog mParentDialog = null;

	public Cocos2dxEditTextBoxDialogLayout(final Context pContext, final Dialog pParentDialog) {
		super(pContext);

		this.mParentDialog = pParentDialog;
	}

	@Override
	public boolean dispatchKeyEventPreIme(final KeyEvent pKeyEvent) {
		// Back released while the keyboard is open: the dialog closes with it.
		if (pKeyEvent.getAction() == KeyEvent.ACTION_UP && pKeyEvent.getKeyCode() == KeyEvent.KEYCODE_BACK) {
			this.mParentDialog.onBackPressed();
		}

		return super.dispatchKeyEventPreIme(pKeyEvent);
	}
}
