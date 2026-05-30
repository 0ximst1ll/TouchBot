package com.lxyxlx.touchbot;

import android.net.LocalServerSocket;
import android.net.LocalSocket;
import android.net.LocalSocketAddress;
import android.os.Handler;
import android.util.Log;

import com.google.gson.Gson;
import com.lxyxlx.touchbot.adapter.ScriptListAdapter;

import java.io.BufferedReader;
import java.io.IOException;
import java.io.InputStreamReader;
import java.lang.reflect.Type;

//TODO 放到Service中
public class IPC {

    public static JavaData.Message sendMsg(String path, JavaData.Message msg) {

        try {
            String message = JavaData.msg2Json(msg);
            Log.e(Config.TAG, "发送 : " + message);
            LocalSocket sender = new LocalSocket();
            sender.connect(new LocalSocketAddress(path));
            sender.getOutputStream().write(message.getBytes());
            sender.shutdownOutput();
            BufferedReader br = new BufferedReader(new InputStreamReader(sender.getInputStream()));
            String line = null;
            StringBuilder sb = new StringBuilder();
            while ((line = br.readLine()) != null) {
                sb.append(line);
            }
            br.close();
            sender.close();
            Log.e(Config.TAG, "接收 : " + sb.toString());
            return JavaData.json2Msg(sb.toString());
        } catch (Exception e) {
            e.printStackTrace();
            Log.e(Config.TAG, "Exception : " + e.getMessage());

        }
        return null;
    }

    private static Handler handler = new Handler() {
        @Override
        public void handleMessage(android.os.Message msg) {
            super.handleMessage(msg);
            JavaData.Message bean = JavaData.json2Msg(msg.obj.toString());
            if (bean != null) {
                switch (bean.type){
                    case JavaData.VOLUME_DOWN: case JavaData.VOLUME_UP:
                    {
                        if (bean.type == JavaData.VOLUME_UP) {

                            if (bean.flag > 0) {
                                RequestSocketImpl.getInstance().stopRecord();
                            } else {
                                RequestSocketImpl.getInstance().startRecord();
                            }
                        }
                        if (bean.type == JavaData.VOLUME_DOWN) {
                            if (bean.flag > 0) {
                                RequestSocketImpl.getInstance().stopRun();
                            } else {
                                String path = ScriptListAdapter.selectedScript;
                                RequestSocketImpl.getInstance().startRun(path);
                            }
                        }
                        break;
                    }
                    case JavaData.RUNAPP:
                        RequestSocketImpl.getInstance().runApp(bean.msg1);
                    case JavaData.TOAST:
                        //TODO
                        RequestSocketImpl.getInstance().toastShow(bean.msg1);
                        break;
                    case JavaData.DIALOG:
                        RequestSocketImpl.getInstance().dialogShow(bean.msg1);
                        break;
                    default:
                        //RequestSocketImpl.getInstance().toastShow(bean.msg1);
                        Log.d(Config.TAG, bean.msg1);
                        break;
                }
            }
        }
    };


    /* 本地接受服务端 */
    //TODO 实时返回
    public static void startLocalServer(final String path) {
        new Thread(new Runnable() {
            @Override
            public void run() {
                try {
                    LocalServerSocket serverSocket = new LocalServerSocket(path);
                    while (true) {
                        LocalSocket socket = serverSocket.accept();
                        byte[] buff = new byte[1024];
                        int len = socket.getInputStream().read(buff);
                        socket.shutdownInput();
                        //TODO 将消息重新发回去
                        socket.getOutputStream().write(buff, 0, len);
                        Log.e(Config.TAG, "IPC Receive:  " + new String(buff, 0, len));
                        socket.close();
                        android.os.Message message = handler.obtainMessage();
                        message.obj = new String(buff, 0, len);
                        handler.sendMessage(message);
                    }
                } catch (IOException e) {
                    e.printStackTrace();
                }
            }
        }).start();
    }

}
