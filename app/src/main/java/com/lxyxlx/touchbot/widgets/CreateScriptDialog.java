package com.lxyxlx.touchbot.widgets;

import android.app.Dialog;
import android.content.Context;
import android.os.Bundle;
import android.view.LayoutInflater;
import android.view.View;
import android.view.Window;
import android.view.WindowManager;
import android.widget.EditText;
import android.widget.LinearLayout;

import com.lxyxlx.touchbot.R;

import androidx.annotation.NonNull;

public class CreateScriptDialog extends Dialog {

    private Context context;
    private LinearLayout llCancel;
    private LinearLayout llConfirm;
    private EditText edtName;

    public CreateScriptDialog(@NonNull Context context) {
        super(context, R.style.CustomDialog);
        this.context = context;
    }

    @Override
    protected void onCreate(Bundle savedInstanceState) {
        // TODO Auto-generated method stub
        super.onCreate(savedInstanceState);
        init();
    }

    public void init() {
        LayoutInflater inflater = LayoutInflater.from(context);
        View view = inflater.inflate(R.layout.create_script_dialog, null);
        setContentView(view);

        llConfirm = view.findViewById(R.id.ll_create_script_confirm);
        llCancel = view.findViewById(R.id.ll_create_script_cancel);
        edtName = view.findViewById(R.id.edt_create_script_name);

        final Window dialogWindow = getWindow();
        WindowManager.LayoutParams lp = dialogWindow.getAttributes();
        int screenWidth = dialogWindow.getWindowManager().getDefaultDisplay().getWidth(); // 屏幕宽
        int screenHeight = dialogWindow.getWindowManager().getDefaultDisplay().getHeight(); // 屏幕高
        lp.width = (int)(screenWidth * 0.7);
        dialogWindow.setAttributes(lp);

        llCancel.setOnClickListener(new View.OnClickListener() {
            @Override
            public void onClick(View v) {
                dismiss();
            }
        });
    }

    public void setConfirmClickListener(View.OnClickListener onClickListener){
        llConfirm.setOnClickListener(onClickListener);
    }

    public String getInputText(){
        return edtName.getText().toString();
    }
}


