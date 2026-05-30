package com.lxyxlx.touchbot.widgets;

import android.app.Dialog;
import android.content.Context;
import android.os.Bundle;
import android.view.LayoutInflater;
import android.view.View;
import android.view.Window;
import android.view.WindowManager;
import android.widget.LinearLayout;
import android.widget.TextView;

import com.lxyxlx.touchbot.R;

import androidx.annotation.NonNull;

public class LuaImplDialog extends Dialog {

    private Context context;
    private LinearLayout llConfirm;
    private TextView tvContent;

    private String content = "";

    public LuaImplDialog(@NonNull Context context) {
        super(context, R.style.CustomDialog);
        this.context = context;
    }

    public LuaImplDialog(@NonNull Context context, String content) {
        super(context, R.style.CustomDialog);
        this.context = context;
        this.content = content;
    }

    @Override
    protected void onCreate(Bundle savedInstanceState) {
        // TODO Auto-generated method stub
        super.onCreate(savedInstanceState);
        init();
    }

    public void init() {
        LayoutInflater inflater = LayoutInflater.from(context);
        View view = inflater.inflate(R.layout.lua_impl_dialog, null);
        setContentView(view);

        llConfirm = view.findViewById(R.id.ll_lua_impl_confirm);
        tvContent = view.findViewById(R.id.tv_lua_impl_content);

        tvContent.setText(content);

        final Window dialogWindow = getWindow();
        dialogWindow.setType(WindowManager.LayoutParams.TYPE_SYSTEM_ALERT);
        WindowManager.LayoutParams lp = dialogWindow.getAttributes();
        int screenWidth = dialogWindow.getWindowManager().getDefaultDisplay().getWidth(); // 屏幕宽
        int screenHeight = dialogWindow.getWindowManager().getDefaultDisplay().getHeight(); // 屏幕高
        lp.width = (int)(screenWidth * 0.7);
        dialogWindow.setAttributes(lp);

        llConfirm.setOnClickListener(new View.OnClickListener() {
            @Override
            public void onClick(View v) {
                dismiss();
            }
        });
    }

}


