package com.lxyxlx.touchbot.widgets;

import android.app.Dialog;
import android.content.Context;
import android.os.Bundle;
import android.util.DisplayMetrics;
import android.util.Log;
import android.view.Display;
import android.view.Gravity;
import android.view.LayoutInflater;
import android.view.View;
import android.view.ViewGroup;
import android.view.Window;
import android.view.WindowManager;
import android.widget.TextView;
import android.widget.Toast;

import com.lxyxlx.touchbot.Config;
import com.lxyxlx.touchbot.R;

import androidx.annotation.NonNull;
import androidx.annotation.Nullable;

public class ScriptItemMenuDialog extends Dialog {

    private Context context;
    private TextView tvRun;
    private int y;


    public ScriptItemMenuDialog(@NonNull Context context) {
        super(context, R.style.CustomDialog);
        this.context = context;
    }

    public ScriptItemMenuDialog(@NonNull Context context, int y) {
        super(context, R.style.CustomDialog);
        this.context = context;
        this.y = y;
    }


    @Override
    protected void onCreate(Bundle savedInstanceState) {
        // TODO Auto-generated method stub
        super.onCreate(savedInstanceState);
        init();
    }

    public void init() {


        LayoutInflater inflater = LayoutInflater.from(context);
        View view = inflater.inflate(R.layout.scriptitem_menu_dialog, null);
        setContentView(view);

        tvRun = view.findViewById(R.id.tv_script_item_run);
    }


    public void setRunClickListener(View.OnClickListener onClickListener){
        tvRun.setOnClickListener(onClickListener);
    }

    @Override
    public void onWindowFocusChanged (boolean hasFocus) {
        super.onWindowFocusChanged(hasFocus);

        int height=getWindow().getDecorView().getHeight();

        WindowManager wm = (WindowManager) context
                .getSystemService(Context.WINDOW_SERVICE);
        int screenHeight = wm.getDefaultDisplay().getHeight();

        final Window dialogWindow = getWindow();
        WindowManager.LayoutParams lp = dialogWindow.getAttributes();
        lp.gravity = Gravity.TOP | Gravity.RIGHT;
        //lp.width = WindowManager.LayoutParams.WRAP_CONTENT;
        //lp.height = WindowManager.LayoutParams.WRAP_CONTENT;

        if(y + height + 40 > screenHeight){
            lp.y = y - height - 40 - 20;
        }else{
            lp.y = y + 40;
        }
        lp.dimAmount =0f;
        dialogWindow.setAttributes(lp);
    }

}

