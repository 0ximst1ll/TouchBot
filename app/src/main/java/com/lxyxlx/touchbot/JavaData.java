package com.lxyxlx.touchbot;

import com.google.gson.Gson;

import java.io.Serializable;

public class JavaData implements Serializable {

    public static final int ERROR_CODE = -1;

    public static final int VOLUME_DOWN = 114;
    public static final int VOLUME_UP = 115;

    // 开始录制
    public static final int START_RECORD = 1;
    // 结束录制
    public static final int STOP_RECORD = 1 << 1;

    // 运行脚本
    public static final int RUN_LUA = 1 << 2;
    // 停止运行脚本
    public static final int STOP_LUA = 1 << 3;
    // 设置脚本路径
    public static final int SET_PATH = 1 << 5;

    // 设置脚本路径
    public static final int KILL_SERVICE = 1 << 6;


    public static final int CHECK_SERVICE = 0x1000;

    public static final int TOAST = 0x2000;

    //启动APP
    public static final int RUNAPP = 0x2001;

    public static final int DIALOG = 0x2002;



    public static class Message implements Serializable {
        //  1 录制  2 运行  0
        public int flag;
        public int height;
        public String msg1;
        public String msg2;
        public String msg3;
        public int type;
        public int width;
        public int x;
        public int y;

        public Message(int type, String msg1) {
            this.type = type;
            this.msg1 = msg1;
        }

        public String toString() {
            return "Message [type=" + this.type + ", msg1=" + this.msg1 + ", msg2=" + this.msg2 + ", flag=" + this.flag + ", x=" + this.x + ", y=" + this.y + ", width=" + this.width + ", height=" + this.height + "]";
        }
    }

    public static String msg2Json(Message bean) {
        return JsonUtil.toJson(bean);
    }

    public static Message json2Msg(String str) {
        return (Message) JsonUtil.jsonToMsg(str, Message.class);
    }
}
