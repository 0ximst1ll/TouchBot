package com.lxyxlx.touchbot;

import android.util.Log;

import java.io.DataInputStream;
import java.io.DataOutputStream;

//本地接口
public class NativeImpl {


    static{
        System.load(String.format("/data/data/%s/lib/libc++_shared.so",BuildConfig.APPLICATION_ID));
        System.load(String.format("/data/data/%s/lib/libtouchbot.so",BuildConfig.APPLICATION_ID));
    }
    // su命令
    public static boolean suCmd(String cmd) {
        Log.e("Shell", cmd);
        boolean retval = false;
        Process suProcess;

        try {
            suProcess = Runtime.getRuntime().exec("su");

            DataOutputStream os = new DataOutputStream(
                    suProcess.getOutputStream());
            DataInputStream osRes = new DataInputStream(
                    suProcess.getInputStream());

            if (null != os && null != osRes) {
                // Getting the id of the current user to check if this is root
                os.writeBytes("id\n");
                os.flush();

                String currUid = osRes.readLine();
                boolean exitSu = false;
                if (null == currUid) {
                    retval = false;
                    exitSu = false;
                    Log.d("ROOT", "Can't get root access or denied by user");
                } else if (true == currUid.contains("uid=0")) {
                    retval = true;
                    exitSu = true;
                    Log.d("ROOT", "Root access granted");
                    os.writeBytes(cmd + "\n");
                    os.flush();

                } else {
                    retval = false;
                    exitSu = true;
                    Log.d("ROOT", "Root access rejected: " + currUid);
                }

                if (exitSu) {
                    os.writeBytes("exit\n");
                    os.flush();
                }
            }
        } catch (Exception e) {
            // Can't get root !
            // Probably broken pipe exception on trying to write to output
            // stream after su failed, meaning that the device is not rooted

            retval = false;
            Log.d("ROOT", "Root access rejected [" + e.getClass().getName()
                    + "] : " + e.getMessage());
        }

        return retval;
    }


    public native static void localServer(String path);

    public native static void setLocalSocketPath(String path);

}
