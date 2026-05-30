package com.lxyxlx.touchbot.activity;

import android.app.Activity;
import android.graphics.Color;
import android.os.Build;
import android.os.Bundle;
import android.view.View;
import android.widget.EditText;
import android.widget.LinearLayout;
import android.widget.TextView;
import android.widget.Toast;

import com.lxyxlx.touchbot.FileUtil;
import com.lxyxlx.touchbot.R;

//TODO 性能优化
public class EditScriptActivity extends Activity implements View.OnClickListener {

    private LinearLayout llBack;

    private TextView tvSave;
    private TextView tvName;
    private EditText edtScriptContent;

    private String filePath;
    private String content;


    @Override
    protected void onCreate(Bundle savedInstanceState) {
        super.onCreate(savedInstanceState);
        setContentView(R.layout.activity_edit_script);

        if (Build.VERSION.SDK_INT >= 21) {
            View decorView = getWindow().getDecorView();
            int option = View.SYSTEM_UI_FLAG_LAYOUT_FULLSCREEN
                    | View.SYSTEM_UI_FLAG_LAYOUT_STABLE;
            decorView.setSystemUiVisibility(option);
            getWindow().setStatusBarColor(Color.TRANSPARENT);
            decorView.setSystemUiVisibility(View.SYSTEM_UI_FLAG_LIGHT_STATUS_BAR);
        }

        llBack = findViewById(R.id.ll_edit_back);
        tvSave = findViewById(R.id.tv_save_file);
        tvName = findViewById(R.id.tv_edit_name);
        edtScriptContent = findViewById(R.id.edt_script_content);

        filePath = getIntent().getStringExtra("path");
        String name = filePath.substring(filePath.lastIndexOf("/")+1);
        content = FileUtil.readFile(filePath);

        tvName.setText(name);
        edtScriptContent.setText(content);
        llBack.setOnClickListener(this);
        tvSave.setOnClickListener(this);
    }


    @Override
    public void onClick(View v) {
        if(v == llBack) {
            this.finish();
        }else if(v == tvSave){
            content = edtScriptContent.getText().toString();
            if(FileUtil.writeFile(filePath, content)){
                Toast.makeText(this, "保存成功", Toast.LENGTH_SHORT).show();
            }else{
                Toast.makeText(this, "保存失败", Toast.LENGTH_SHORT).show();
            }
        }
    }
}

