package com.lxyxlx.touchbot.widgets;

import android.app.Dialog;
import android.content.Context;
import android.os.Bundle;
import android.util.DisplayMetrics;
import android.view.Gravity;
import android.view.LayoutInflater;
import android.view.View;
import android.view.ViewGroup;
import android.view.Window;
import android.view.WindowManager;
import android.widget.TextView;
import android.widget.Toast;

import com.lxyxlx.touchbot.R;

import androidx.annotation.NonNull;

public class ScriptAddMenuDialog extends Dialog {

    private Context context;
    private TextView tvNewScript;
    private TextView tvRecordScript;
    private TextView tvImportScript;

    public ScriptAddMenuDialog(@NonNull Context context) {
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
        View view = inflater.inflate(R.layout.add_script_dialog, null);
        setContentView(view);

        tvNewScript = view.findViewById(R.id.tv_new_script);
        tvRecordScript = view.findViewById(R.id.tv_record_script);
        tvImportScript = view.findViewById(R.id.tv_import_script);

        final Window dialogWindow = getWindow();
        WindowManager.LayoutParams lp = dialogWindow.getAttributes();
        lp.gravity = Gravity.TOP | Gravity.LEFT;
        //lp.width = WindowManager.LayoutParams.WRAP_CONTENT;
        //lp.height = WindowManager.LayoutParams.WRAP_CONTENT;
        lp.dimAmount =0f;
        dialogWindow.setAttributes(lp);
    }

    public void setNewClickListener(View.OnClickListener onClickListener){
        tvNewScript.setOnClickListener(onClickListener);
    }

    public void setRecordClickListener(View.OnClickListener onClickListener){
        tvRecordScript.setOnClickListener(onClickListener);
    }

    public void setImportClickListener(View.OnClickListener onClickListener){
        tvImportScript.setOnClickListener(onClickListener);
    }

}
