package com.lxyxlx.touchbot;

import android.Manifest;
import android.content.Context;
import android.content.res.AssetManager;
import android.util.Log;

import java.io.File;
import java.io.FileInputStream;
import java.io.FileNotFoundException;
import java.io.FileOutputStream;
import java.io.FileWriter;
import java.io.IOException;
import java.io.InputStream;
import java.nio.channels.FileChannel;

import pub.devrel.easypermissions.EasyPermissions;

public class FileUtil {

    private static final String TAG = FileUtil.class.getName();

    public static final String TOUCH_DIR = "/sdcard/TouchBot/";
    public static final String LUA_DIR = "/sdcard/TouchBot/lua/";
    public static final String SCREENSHOT_DIR = "/sdcard/TouchBot/screenshot/";
    public static final String RES_DIR = "/sdcard/TouchBot/res/";
    public static final String CONFIG_DIR = "/sdcard/TouchBot/config/";
    public static final String LOG_DIR = "/sdcard/TouchBot/log/";

    public static String mkdirs(String path) {
        File file = new File(path);
        if (!file.exists()) {
            file.mkdirs();
        }
        return file.getAbsolutePath();
    }

    public static void copyFile(String source, String dest) {
        FileChannel input = null;
        FileChannel output = null;
        try {
            input = new FileInputStream(new File(source)).getChannel();
            output = new FileOutputStream(new File(dest)).getChannel();
            output.transferFrom(input, 0, input.size());
            input.close();
            output.close();
        } catch (Exception e) {
            Log.w(TAG + "copyNio", "error occur while copy", e);
        } finally {

        }
    }

    public static boolean deleteFile(String filePath) {
        File file = new File(filePath);
        if (file.isFile() && file.exists()) {
            return file.delete();
        }
        return false;
    }

    public static boolean hasPermission(Context context) {
        String[] perms = {Manifest.permission.READ_EXTERNAL_STORAGE, Manifest.permission.WRITE_EXTERNAL_STORAGE};
        if (EasyPermissions.hasPermissions(context, perms)) {
            return true;
        }
        return false;
    }

    public static boolean writeFile(String path, String content) {
        File file = new File(path);
        try {
            if (file.exists()) {
                file.delete();
            }
            if (file.createNewFile()) {
                FileWriter writer = new FileWriter(file);
                writer.write(content);
                writer.flush();
                writer.close();
                return true;
            }
        } catch (FileNotFoundException e) {
            e.printStackTrace();
        } catch (IOException e) {
            e.printStackTrace();
        }
        return false;
    }

    public static String readFile(String path) {
        String result = null;
        try {
            File f = new File(path);
            int length = (int) f.length();
            byte[] buff = new byte[length];
            FileInputStream fin = new FileInputStream(f);
            fin.read(buff);
            fin.close();
            result = new String(buff, "UTF-8");
        } catch (Exception e) {
            e.printStackTrace();
        }
        return result;
    }

    public static boolean renameFile(String oldPath, String newPath) {
        File file = new File(oldPath);
        return file.renameTo(new File(newPath));
    }

    public static boolean copyAssets(Context context, String oldPath, String newPath) {
        boolean isCopy = true;
        AssetManager mAssetManger = context.getAssets();
        String[] fileNames = new String[0];
        try {
            fileNames = mAssetManger.list(oldPath);
            if (fileNames.length > 0) {
                File file = new File(newPath);
                if(!file.exists()) {
                    file.mkdirs();
                    for (String fileName : fileNames) {
                        if (oldPath.equals(""))
                            copyAssets(context, fileName, newPath + "/" + fileName);
                        else
                            copyAssets(context, oldPath + "/" + fileName, newPath + "/" + fileName);
                    }
                }
            } else {
                InputStream is = mAssetManger.open(oldPath);
                File file = new File(newPath);
                if(!file.exists()) {
                    FileOutputStream fos = new FileOutputStream(new File(newPath));
                    byte[] buffer = new byte[1024];
                    int byteCount = 0;
                    while ((byteCount = is.read(buffer)) != -1) {
                        fos.write(buffer, 0, byteCount);
                    }
                    fos.flush();
                    is.close();
                    fos.close();
                }
            }
        } catch (IOException e) {
            e.printStackTrace();
        }
        return isCopy;
    }
}
