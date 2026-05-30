package com.lxyxlx.touchbot;

import android.graphics.Bitmap;
import android.graphics.BitmapFactory;
import android.graphics.Canvas;
import android.graphics.ColorMatrix;
import android.graphics.ColorMatrixColorFilter;
import android.graphics.Matrix;
import android.graphics.Paint;
import android.text.TextUtils;
import android.util.Log;

import com.googlecode.tesseract.android.TessBaseAPI;


import java.io.File;
import java.io.FileInputStream;
import java.io.FileNotFoundException;
import java.io.IOException;


public class TesseractManager {

    /**
     * 灰度化处理
     */
    public static Bitmap convertGray(Bitmap bitmap3) {
        ColorMatrix colorMatrix = new ColorMatrix();
        colorMatrix.setSaturation(0);
        ColorMatrixColorFilter filter = new ColorMatrixColorFilter(colorMatrix);

        Paint paint = new Paint();
        paint.setColorFilter(filter);
        Bitmap result = Bitmap.createBitmap(bitmap3.getWidth(), bitmap3.getHeight(), Bitmap.Config.ARGB_8888);
        Canvas canvas = new Canvas(result);

        canvas.drawBitmap(bitmap3, 0, 0, paint);
        return result;
    }


    //TODO dialog
    //TODO 识别模式
    public static String getOcrText(int x1, int y1, int x2, int y2, int lan, String whiteList){
        String language = null;
        String result = "";
        Bitmap bitmapScreen;
        if (lan == 0) {
            language = "eng";
        } else {
            language = "chi_sim";
        }
        File targ = new File(FileUtil.RES_DIR +  "/tessdata/" + language + ".traineddata");
        if(!targ.exists()){
            Log.d(Config.TAG, "字库不存在，请在" + FileUtil.RES_DIR + "tessdata/" + "目录下放入字库");
            return "";
        }

        if(x2 - x1 <=0 || y2 - y1 <=0){
            return "";
        }

        try {

            bitmapScreen = ServiceManager.shard().getDisplayManager().screenshot();
            if(bitmapScreen == null){
                bitmapScreen = ServiceManager.shard().getDisplayManager().screenshot2();
                if(bitmapScreen == null){
                    Log.d(Config.TAG, "screenshot failed");
                    return "";
                }
            }

            if(x1 > bitmapScreen.getWidth() || x2 > bitmapScreen.getWidth() || y1 > bitmapScreen.getHeight() || y2 > bitmapScreen.getHeight()){
                return "";
            }

            Bitmap bitmapPart =Bitmap.createBitmap(bitmapScreen, x1 , y1, x2 - x1, y2 - y1);

            TessBaseAPI baseApi = new TessBaseAPI();

            baseApi.init(FileUtil.RES_DIR, language);

            if (!TextUtils.isEmpty(whiteList)) {
                baseApi.setVariable(TessBaseAPI.VAR_CHAR_WHITELIST, whiteList);
            }


            Matrix matrix = new Matrix();
            matrix.postScale(2,2); //长和宽放大缩小的比例
            Bitmap resizeBmp = Bitmap.createBitmap(bitmapPart,0,0,bitmapPart.getWidth(),bitmapPart.getHeight(),matrix,true);

            Bitmap bitmap  = convertGray(resizeBmp);

            baseApi.setImage(bitmap);

            result = baseApi.getUTF8Text();

            baseApi.clear();
            baseApi.end();

        }catch (Exception e){
            Log.d(Config.TAG, "Exception: " + e.getMessage());
        }
        if (TextUtils.isEmpty(result)) {

            return "";
        }

        return result;
    }
}
