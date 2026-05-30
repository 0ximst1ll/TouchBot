package com.lxyxlx.touchbot.activity;

import android.Manifest;
import android.app.Activity;
import android.content.ContentResolver;
import android.content.Context;
import android.database.Cursor;
import android.graphics.Color;
import android.net.Uri;
import android.os.Build;
import android.os.Bundle;
import android.provider.MediaStore;
import android.view.View;
import android.widget.LinearLayout;
import android.widget.TextView;

import com.lxyxlx.touchbot.FileUtil;
import com.lxyxlx.touchbot.adapter.ImportListAdapter;
import com.lxyxlx.touchbot.R;

import java.util.ArrayList;

import androidx.recyclerview.widget.LinearLayoutManager;
import androidx.recyclerview.widget.RecyclerView;
import pub.devrel.easypermissions.EasyPermissions;

//TODO 改成文件选取
public class ImportFileActivity extends Activity implements View.OnClickListener {

    private LinearLayout llBack;

    private TextView tvImport;

    private RecyclerView rlvImportList;

    private ArrayList<String> importList;

    private ImportListAdapter importListAdapter;

    @Override
    protected void onCreate(Bundle savedInstanceState) {
        super.onCreate(savedInstanceState);
        setContentView(R.layout.activity_importfile);

        if (Build.VERSION.SDK_INT >= 21) {
            View decorView = getWindow().getDecorView();
            int option = View.SYSTEM_UI_FLAG_LAYOUT_FULLSCREEN
                    | View.SYSTEM_UI_FLAG_LAYOUT_STABLE;
            decorView.setSystemUiVisibility(option);
            getWindow().setStatusBarColor(Color.TRANSPARENT);
            decorView.setSystemUiVisibility(View.SYSTEM_UI_FLAG_LIGHT_STATUS_BAR);
        }


        rlvImportList = findViewById(R.id.rlv_import_list);
        llBack = findViewById(R.id.ll_import_back);
        tvImport = findViewById(R.id.tv_import_file);

        importList = new ArrayList<>();

        importList = getSpecificTypeOfFile(this, new String[]{".lua"});

        importListAdapter = new ImportListAdapter(importList);

        rlvImportList.setLayoutManager(new LinearLayoutManager(this));
        rlvImportList.setAdapter(importListAdapter);

        llBack.setOnClickListener(this);
        tvImport.setOnClickListener(this);
    }


    public ArrayList<String> getSpecificTypeOfFile(Context context, String[] extension) {

        String[] perms = {Manifest.permission.READ_EXTERNAL_STORAGE, Manifest.permission.WRITE_EXTERNAL_STORAGE};

        ArrayList<String> result = new ArrayList<>();

        if (!EasyPermissions.hasPermissions(context, perms)) {
            return result;
        }

        //从外存中获取
        Uri fileUri = MediaStore.Files.getContentUri("external");
        //筛选列，这里只筛选了：文件路径和不含后缀的文件名
        String[] projection = new String[]{
                MediaStore.Files.FileColumns.DATA, MediaStore.Files.FileColumns.TITLE
        };
        //构造筛选语句
        String selection = "";
        for (int i = 0; i < extension.length; i++) {
            if (i != 0) {
                selection = selection + " OR ";
            }
            selection = selection + MediaStore.Files.FileColumns.DATA + " LIKE '%" + extension[i] + "'";
        }
        //按时间递增顺序对结果进行排序;待会从后往前移动游标就可实现时间递减
        String sortOrder = MediaStore.Files.FileColumns.DATE_MODIFIED;
        //获取内容解析器对象
        ContentResolver resolver = context.getContentResolver();
        //获取游标
        Cursor cursor = resolver.query(fileUri, projection, selection, null, sortOrder);
        if (cursor == null)
            return null;
        //游标从最后开始往前递减，以此实现时间递减顺序（最近访问的文件，优先显示）
        if (cursor.moveToLast()) {
            do {
                //输出文件的完整路径
                String data = cursor.getString(0);
                if(!data.startsWith(FileUtil.TOUCH_DIR)){
                    result.add(data);
                }
            } while (cursor.moveToPrevious());
        }
        cursor.close();

        return result;
    }

    @Override
    public void onClick(View v) {
        if(v == llBack){
            this.finish();
        }else if(v == tvImport){
            ArrayList<String> selectedList= (ArrayList<String>)importListAdapter.getSelectedList();
            for(String path : selectedList){
                String fileName = path.substring(path.lastIndexOf("/")+1);
                FileUtil.copyFile(path, FileUtil.LUA_DIR + fileName);
            }
            this.finish();
        }
    }
}
