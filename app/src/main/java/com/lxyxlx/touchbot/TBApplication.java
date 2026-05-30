package com.lxyxlx.touchbot;

import android.app.Application;

public class TBApplication extends Application {

    private RequestSocketImpl requestSocketImpl;


    @Override
    public void onCreate () {
        super.onCreate();

        //初始化脚本控制器
        if(this.requestSocketImpl == null) {
            this.requestSocketImpl = RequestSocketImpl.getInstance();
        }

        this.requestSocketImpl.init(this);

        //启动IPC服务
        IPC.startLocalServer(getFilesDir().getPath());
    }

}
