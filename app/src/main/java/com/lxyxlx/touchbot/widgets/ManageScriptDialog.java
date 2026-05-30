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

public class ManageScriptDialog extends Dialog {

    private Context context;
    private LinearLayout llDeleteScript;
    private LinearLayout llEditScript;
    private LinearLayout llRenameScript;
    private TextView tvScriptName;

    private String scriptName = "";

    public ManageScriptDialog(@NonNull Context context) {
        super(context, R.style.CustomDialog);
        this.context = context;
    }

    public ManageScriptDialog(@NonNull Context context, String scriptName) {
        super(context, R.style.CustomDialog);
        this.context = context;
        this.scriptName = scriptName;
    }

    @Override
    protected void onCreate(Bundle savedInstanceState) {
        // TODO Auto-generated method stub
        super.onCreate(savedInstanceState);
        init();
    }

    public void init() {
        LayoutInflater inflater = LayoutInflater.from(context);
        View view = inflater.inflate(R.layout.manage_script_dialog, null);
        setContentView(view);

        llDeleteScript = view.findViewById(R.id.ll_manage_script_delete);
        llEditScript = view.findViewById(R.id.ll_manage_script_edit);
        llRenameScript = view.findViewById(R.id.ll_manage_script_rename);
        tvScriptName = view.findViewById(R.id.tv_manage_script_name);

        tvScriptName.setText(scriptName);

        final Window dialogWindow = getWindow();
        WindowManager.LayoutParams lp = dialogWindow.getAttributes();
        int screenWidth = dialogWindow.getWindowManager().getDefaultDisplay().getWidth(); // 屏幕宽
        int screenHeight = dialogWindow.getWindowManager().getDefaultDisplay().getHeight(); // 屏幕高
        lp.width = (int)(screenWidth * 0.7);
        dialogWindow.setAttributes(lp);
    }

    public void setDeleteClickListener(View.OnClickListener onClickListener){
        llDeleteScript.setOnClickListener(onClickListener);
    }

    public void setEditClickListener(View.OnClickListener onClickListener){
        llEditScript.setOnClickListener(onClickListener);

    }

    public void setRenameClickListener(View.OnClickListener onClickListener){
        llRenameScript.setOnClickListener(onClickListener);
    }

}

