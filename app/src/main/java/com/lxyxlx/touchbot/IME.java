package com.lxyxlx.touchbot;


import android.content.BroadcastReceiver;
import android.content.Context;
import android.content.Intent;
import android.content.IntentFilter;
import android.inputmethodservice.InputMethodService;
import android.inputmethodservice.KeyboardView;
import android.os.Handler;
import android.util.Log;
import android.view.View;
import android.view.inputmethod.EditorInfo;
import android.view.inputmethod.InputConnection;

import androidx.core.app.NotificationCompat;

public class IME extends InputMethodService {
    public static Handler mgHandler;
    private KeyboardView inputview;
    EditorInfo mInputEditorInfo;


    public static final String ACTION_INPUT_TEXT = "com.lxyxlx.touchbot.ACTION_INPUT_TEXT";
    private BroadcastReceiver mReceiver = null;

    class IMEBroadcastReceiver extends BroadcastReceiver {
        IMEBroadcastReceiver() {
        }

        //TODO 优化 参考触动精灵
        public void onReceive(Context context, Intent intent) {
            if (intent.getAction().equals(IME.ACTION_INPUT_TEXT)) {
                String stringExtra = intent.getStringExtra(NotificationCompat.CATEGORY_MESSAGE);
                InputConnection currentInputConnection = IME.this.getCurrentInputConnection();
                currentInputConnection.commitText(stringExtra, stringExtra.length());
//                if (stringExtra != null) {
//                    InputConnection currentInputConnection = IME.this.getCurrentInputConnection();
//                    if (currentInputConnection != null) {
//                        for (int i = 0; i < stringExtra.length(); i++) {
//                            char charAt = stringExtra.charAt(i);
//                            if (charAt == 8) {
//                                currentInputConnection.deleteSurroundingText(1, 0);
//                            } else {
//                                currentInputConnection.commitText(String.valueOf(charAt), 1);
//                            }
//                        }
//                    }
//                }
            }
        }
    }


    public void onCreate() {
        super.onCreate();
        if (this.mReceiver == null) {
            IntentFilter intentFilter = new IntentFilter(ACTION_INPUT_TEXT);
            this.mReceiver = new IMEBroadcastReceiver();
            registerReceiver(this.mReceiver, intentFilter);
        }
    }

    public View onCreateInputView() {
        return this.inputview;
    }

    public boolean onEvaluateFullscreenMode() {
        if (!(getResources().getConfiguration().orientation != 2 || this.mInputEditorInfo == null || (this.mInputEditorInfo.imeOptions & 268435456) == 0)) {
        }
        return false;
    }

    public void onFinishInputView(boolean finishingInput) {
        super.onFinishInputView(finishingInput);
    }

    public void onDestroy() {
        super.onDestroy();
        BroadcastReceiver broadcastReceiver = this.mReceiver;
        if (broadcastReceiver != null) {
            unregisterReceiver(broadcastReceiver);
        }
    }
}
