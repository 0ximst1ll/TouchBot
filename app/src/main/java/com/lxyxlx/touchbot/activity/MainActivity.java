package com.lxyxlx.touchbot.activity;

import androidx.annotation.RequiresApi;
import androidx.appcompat.app.AppCompatActivity;
import androidx.fragment.app.Fragment;
import androidx.fragment.app.FragmentManager;
import androidx.fragment.app.FragmentTransaction;
import pub.devrel.easypermissions.EasyPermissions;

import android.Manifest;
import android.annotation.TargetApi;
import android.content.Intent;
import android.graphics.Color;
import android.graphics.drawable.Drawable;
import android.net.Uri;
import android.os.Build;
import android.os.Bundle;
import android.provider.Settings;
import android.util.Log;
import android.view.View;
import android.widget.FrameLayout;
import android.widget.TextView;
import android.widget.Toast;

import com.lxyxlx.touchbot.Config;
import com.lxyxlx.touchbot.FileUtil;
import com.lxyxlx.touchbot.R;

import java.io.File;
import java.util.List;
import java.util.UUID;

public class MainActivity extends AppCompatActivity implements View.OnClickListener, ScriptListFragment.OnFragmentInteractionListener, PreferenceFragment.OnFragmentInteractionListener, EasyPermissions.PermissionCallbacks{

    private TextView tvMenuScriptList;
    private TextView tvMenuPreference;

    private FrameLayout fraMain;

    private FragmentManager fragmentManager;
    private Fragment[] fragments;
    private Fragment current = null;

    //用来识别fragment回传的参数
    @Override
    public void onFragmentInteraction(Uri uri) {

    }

    /**
     * tab的枚举类型
     */
    public enum MenuTab {
        HOME,
        MINE
    }

    @RequiresApi(api = Build.VERSION_CODES.M)
    @Override
    protected void onCreate(Bundle savedInstanceState) {
        super.onCreate(savedInstanceState);
        setContentView(R.layout.activity_main);

        if (Build.VERSION.SDK_INT >= 21) {
            View decorView = getWindow().getDecorView();
            int option = View.SYSTEM_UI_FLAG_LAYOUT_FULLSCREEN
                    | View.SYSTEM_UI_FLAG_LAYOUT_STABLE;
            decorView.setSystemUiVisibility(option);
            getWindow().setStatusBarColor(Color.TRANSPARENT);
            decorView.setSystemUiVisibility(View.SYSTEM_UI_FLAG_LIGHT_STATUS_BAR);
        }

        tvMenuScriptList = findViewById(R.id.tv_menu_srciptlist);
        tvMenuPreference = findViewById(R.id.tv_menu_preference);
        fraMain = findViewById(R.id.fra_main);

        //设置tab图标大小和位置
        Drawable drawableHome = getResources().getDrawable(R.drawable.selector_icon_menu_home);
        drawableHome.setBounds(0,0,80,80);//第一0是距左边距离，第二0是距上边距离，40分别是长宽
        tvMenuScriptList.setCompoundDrawables(null, drawableHome, null, null);

        Drawable drawableMine = getResources().getDrawable(R.drawable.selector_icon_menu_mine);
        drawableMine.setBounds(0, 0, 80, 80);
        tvMenuPreference.setCompoundDrawables(null, drawableMine, null, null);

        fragmentManager= getSupportFragmentManager();

        //目前只有两个tab
        fragments = new Fragment[2];
//        if(savedInstanceState != null){
//            Fragment f1 = fragmentManager.findFragmentByTag(ScriptListFragment.class.getName());
//            if(f1!=null){
//                Log.d("MainActivity", f1.getClass().getName());
//            }
//            fragments[0] = f1;
//            Fragment f2 = fragmentManager.findFragmentByTag(PreferenceFragment.class.getName());
//            if(f2!=null){
//                Log.d("MainActivity", f2.getClass().getName());
//            }
//            fragments[1] = f2;
//        }else{
            fragments[0] = ScriptListFragment.newInstance();
            fragments[1] = PreferenceFragment.newInstance();
//        }


        tvMenuScriptList.setOnClickListener(this);
        tvMenuPreference.setOnClickListener(this);

        requestPermissions();
        if (!Settings.canDrawOverlays(this)) {
            //若未授权则请求权限
            getOverlayPermission();
        }

        activitTab(MenuTab.HOME);

        int height = 0;
        int resourceId = getApplicationContext().getResources().getIdentifier("status_bar_height", "dimen", "android");
        if (resourceId > 0) {
            height = getApplicationContext().getResources().getDimensionPixelSize(resourceId);
        }
    }

    @TargetApi(Build.VERSION_CODES.M)
    private void getOverlayPermission() {
        Intent intent = new Intent(Settings.ACTION_MANAGE_OVERLAY_PERMISSION);
        intent.setData(Uri.parse("package:" + getPackageName()));
        startActivityForResult(intent, 0);
    }

    private void requestPermissions() {
        String[] perms = {Manifest.permission.READ_PHONE_STATE, Manifest.permission.READ_EXTERNAL_STORAGE, Manifest.permission.WRITE_EXTERNAL_STORAGE};
        if (EasyPermissions.hasPermissions(this, perms)) {
            //创建文件夹
            initDirs();
        } else {
            EasyPermissions.requestPermissions(this, "需要权限",
                    1001, perms);
        }
    }

    //TODO 耗时处理
    private void initDirs(){
        FileUtil.mkdirs(FileUtil.LUA_DIR);
        FileUtil.mkdirs(FileUtil.SCREENSHOT_DIR);
        FileUtil.mkdirs(FileUtil.RES_DIR);
        FileUtil.mkdirs(FileUtil.CONFIG_DIR);
        FileUtil.mkdirs(FileUtil.LOG_DIR);
        //拷贝模型目录
        FileUtil.copyAssets(this, "tessdata", FileUtil.RES_DIR + "tessdata");
    }

    private void activitTab(MenuTab menuTab) {

        tvMenuScriptList.setActivated(false);
        tvMenuPreference.setActivated(false);

        FragmentTransaction transaction = fragmentManager.beginTransaction();

        Fragment to = null;

        switch (menuTab) {
            case HOME:
                tvMenuScriptList.setActivated(true);
                to = fragments[0];
                break;
            case MINE:
                tvMenuPreference.setActivated(true);
                to = fragments[1];
                break;
        }

        if(to!= null) {
            if (!to.isAdded()) {	// 先判断是否被add过
                if (current != null) {
                    transaction.hide(current);
                }
                transaction.add(R.id.fra_main, to, to.getClass().getName()).commit(); // 隐藏当前的fragment，add下一个到Activity中
            } else {
                transaction.hide(current).show(to).commit(); // 隐藏当前的fragment，显示下一个
            }
            current = to;
        }
    }

    @Override
    public void onClick(View v) {
        if(v == tvMenuScriptList) {
            activitTab(MenuTab.HOME);
        }else if(v == tvMenuPreference) {
            activitTab(MenuTab.MINE);
        }
    }

    @Override
    public void onRequestPermissionsResult(int requestCode, String[] permissions, int[] grantResults) {
        super.onRequestPermissionsResult(requestCode, permissions, grantResults);

        // Forward results to EasyPermissions
        EasyPermissions.onRequestPermissionsResult(requestCode, permissions, grantResults, this);
    }

    @Override
    public void onPermissionsGranted(int requestCode, List<String> list) {
        // Some permissions have been granted
        //有权限了重新创建文件夹
        initDirs();
    }

    @Override
    public void onPermissionsDenied(int requestCode, List<String> list) {
        // Some permissions have been denied
        // ...
        Toast.makeText(this, "需要SD卡权限才能加载脚本", Toast.LENGTH_SHORT).show();
    }
}
