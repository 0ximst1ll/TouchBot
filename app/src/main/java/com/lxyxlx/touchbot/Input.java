package com.lxyxlx.touchbot;

import android.graphics.Bitmap;
import android.util.Log;

public class Input {

    private static TouchEventManager touchManager;

    private static ServiceManager serviceManager;

    static {
        touchManager = TouchEventManager.shard();
        serviceManager = ServiceManager.shard();
        //release加固的时候需要
        //System.load(String.format("/data/data/%s/lib/libttvmp.so",BuildConfig.APPLICATION_ID));
    }

    private static synchronized void checkTouchManager() {
        if (null == touchManager) {
            touchManager = TouchEventManager.shard();
        }
    }

    //TODO 优化成socket+handler
    public static void main(String[] args) {
        Log.e(Config.TAG, " Main");
//        for (String str : args) {
//            Log.e(Config.TAG, " args " + str);
//
//        }
//        Log.e(Config.TAG, "setLocalSocketPath");
        NativeImpl.setLocalSocketPath(args[1]);

        //启动服务
        NativeImpl.localServer(args[0]);
    }

    //TODO 接口封装

    // clear all data
    public static void clearEvents() {
        checkTouchManager();
        touchManager.clearEvents();
    }

    // -----------------------------------------------------------------
    // touch action down
    public static void touchDown(int id, int x, int y) {
        checkTouchManager();
        touchManager.touchDown(id, x, y);
    }

    // touch action move
    public static void touchMove(int id, int x, int y) {
        checkTouchManager();
        touchManager.touchMove(id, x, y);
    }

    // touch action up
    public static void touchUp(int id, int x, int y) {
        checkTouchManager();
        touchManager.touchUp(id, x, y);
    }

//    public static Bitmap screenshot() {
//        String surfaceClassName;
//        if (Build.VERSION.SDK_INT <= 17) {
//            surfaceClassName = "android.view.Surface";
//
//        } else {
//            surfaceClassName = "android.view.SurfaceControl";
//        }
//        Class<?> classname;
//        Bitmap bm = null;
//        try {
//            classname = Class.forName(surfaceClassName);
//            Method method = classname.getDeclaredMethod("screenshot",
//                    new Class[] { int.class, int.class });
//            bm = (Bitmap) method.invoke(
//                    null,
//                    new Object[] { Integer.valueOf(1080),//分辨率
//                            Integer.valueOf(1920) });
//        } catch (Exception e) {
//            e.printStackTrace();
//        }
//
//        return bm;
//    }


    public static Bitmap screenshot() {
        try {
            return serviceManager.getDisplayManager().screenshot();
        } catch (Exception e) {
            e.printStackTrace();
        }

        return null;
    }

    public static Bitmap screenshot2() {
        try {
            return serviceManager.getDisplayManager().screenshot2();
        } catch (Exception e) {
            e.printStackTrace();
        }

        return null;
    }

    public static int getScreenHeight() {
        try{
            return serviceManager.getDisplayManager().getDisplayInfo().getSize().y;
        }catch (Exception e) {
            e.printStackTrace();
        }
        return 0;
    }


    public static int getScreenWidth() {
        try{
            return serviceManager.getDisplayManager().getDisplayInfo().getSize().x;
        }catch (Exception e) {
            e.printStackTrace();
        }
        return 0;
    }

    public static int getAppHeight() {
        try{
            return serviceManager.getDisplayManager().getAppDisplayInfo().getSize().y;
        }catch (Exception e) {
            e.printStackTrace();
        }
        return 0;
    }


    public static int getAppWidth() {
        try{
            return serviceManager.getDisplayManager().getAppDisplayInfo().getSize().x;
        }catch (Exception e) {
            e.printStackTrace();
        }
        return 0;
    }

    public static HttpResponse httpPostForm(String path, String params) {
        return HttpManager.postFrom(path, params);
    }

    public static byte[] aesEcb128Encrypt(byte[] content, byte[] key) {
        return AES.AesEcb128Encrypt(content, key);
    }

    public static String ocrText(int x1, int y1, int x2, int y2, int lan, String whiteList) {
        return TesseractManager.getOcrText(x1, y1, x2, y2, lan, whiteList);
    }

}
