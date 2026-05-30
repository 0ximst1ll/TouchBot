package com.lxyxlx.touchbot;

import android.content.Context;
import android.content.Intent;
import android.widget.Toast;

import com.lxyxlx.touchbot.adapter.ScriptListAdapter;
import com.lxyxlx.touchbot.widgets.LuaImplDialog;
import com.lxyxlx.touchbot.widgets.ManageScriptDialog;


import java.io.File;
import java.text.SimpleDateFormat;
import java.util.Date;

//TODO Service和Handler
public class RequestSocketImpl {

    private final String TAG = RequestSocketImpl.class.getName();

    private static RequestSocketImpl singleTonInstance;

    private Context mContext;

    public static synchronized RequestSocketImpl getInstance() {
        RequestSocketImpl requestSocketImpl;
        synchronized (RequestSocketImpl.class) {
            if (singleTonInstance == null) {
                singleTonInstance = new RequestSocketImpl();
            }
            requestSocketImpl = singleTonInstance;
        }
        return requestSocketImpl;
    }


    public void init(Context context){
        this.mContext = context;
        startClientSocket();
    }

    /*开启服务  先判断服务是否存在 */
    //TODO 异步回调设置状态
    public synchronized void startClientSocket(){
        JavaData.Message bean = IPC.sendMsg(this.mContext.getPackageName(), new JavaData.Message(JavaData.CHECK_SERVICE, ""));
        if (bean == null) {
            //LogUitl.e(TAG, "approcess启动");
            //启动进程
            String process = new File("/system/bin/app_process32").exists() ? "app_process32" : "app_process";
            String cmd = String.format(process + " / %s", Input.class.getName());
            String path = String.format(":%s", this.mContext.getPackageCodePath());
            String cmd1 = "export CLASSPATH=$CLASSPATH" + path;
            NativeImpl.suCmd("setenforce 0\n" + cmd1 + "\n" + cmd + "   " + this.mContext.getPackageName() + "  " + this.mContext.getFilesDir());
        }
    }

    //getPackageResourcePath apk路径
    //getFilesDir 私有文件夹路径
    public void startRecord() { //"/data/data/" + BuildConfig.APPLICATION_ID +
        SimpleDateFormat simpleDateFormat = new SimpleDateFormat("yyyy-MM-dd-HH-mm-ss");// HH:mm:ss
        Date date = new Date(System.currentTimeMillis());
        String fileName = "record-" + simpleDateFormat.format(date) + ".lua";
        JavaData.Message bean = IPC.sendMsg(this.mContext.getPackageName(), new JavaData.Message(JavaData.START_RECORD, FileUtil.LUA_DIR + fileName));
    }

    public void stopRecord() {
        JavaData.Message bean = IPC.sendMsg(this.mContext.getPackageName(), new JavaData.Message(JavaData.STOP_RECORD, "停止录制"));
    }

    public void stopRun() {
        JavaData.Message bean = IPC.sendMsg(this.mContext.getPackageName(), new JavaData.Message(JavaData.STOP_LUA, "停止运行"));
    }

    public void startRun(String parh) {
        JavaData.Message bean = IPC.sendMsg(this.mContext.getPackageName(), new JavaData.Message(JavaData.RUN_LUA, parh));
    }

    public boolean isServiceRunning() { //"/data/data/" + BuildConfig.APPLICATION_ID +
        JavaData.Message bean = IPC.sendMsg(this.mContext.getPackageName(), new JavaData.Message(JavaData.CHECK_SERVICE, ""));
        if(bean == null) {
            return false;
        }else{
            return true;
        }
    }

    public void killService() {
        JavaData.Message bean = IPC.sendMsg(this.mContext.getPackageName(), new JavaData.Message(JavaData.KILL_SERVICE, "关闭服务"));
        if(bean != null){
            toastShow("关闭服务");
            NativeImpl.suCmd("kill " + bean.msg1);
        }else{
            toastShow("服务不存在");
        }
    }

    public boolean runApp(String packageName) {
        if (packageName == null || packageName.trim().equals("")) {
            return false;
        }
        Intent intent = this.mContext.getPackageManager().getLaunchIntentForPackage(packageName);
        if (intent == null) {
            return false;
        }
        this.mContext.startActivity(intent);
        return true;
    }

    public void toastShow(String str) {
        Toast.makeText(this.mContext, str, Toast.LENGTH_SHORT).show();
    }

    public void dialogShow(String str) {
        final LuaImplDialog luaImplDialog = new LuaImplDialog(mContext, str);
        luaImplDialog.show();
    }

}
