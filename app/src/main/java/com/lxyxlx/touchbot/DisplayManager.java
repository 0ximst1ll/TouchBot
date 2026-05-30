package com.lxyxlx.touchbot;

import android.graphics.Bitmap;
import android.graphics.PixelFormat;
import android.graphics.Point;
import android.graphics.Rect;
import android.media.Image;
import android.media.ImageReader;
import android.os.Build;
import android.os.IBinder;
import android.os.IInterface;
import android.os.SystemClock;
import android.view.Surface;




import java.nio.ByteBuffer;

import androidx.annotation.RequiresApi;

public final class DisplayManager {
    private final IInterface manager;

    public DisplayManager(IInterface manager) {
        this.manager = manager;
    }

    //得到逻辑分辨率
    public DisplayInfo getDisplayInfo() {
        try {
            Object displayInfo = manager.getClass().getMethod("getDisplayInfo", int.class).invoke(manager, 0);
            Class<?> cls = displayInfo.getClass();
            // width and height already take the rotation into account
            int width = cls.getDeclaredField("logicalWidth").getInt(displayInfo);
            int height = cls.getDeclaredField("logicalHeight").getInt(displayInfo);
            int rotation = cls.getDeclaredField("rotation").getInt(displayInfo);
            return new DisplayInfo(new Point(width, height), rotation);
        } catch (Exception e) {
            throw new AssertionError(e);
        }
    }

    //得到App分辨率
    public DisplayInfo getAppDisplayInfo() {
        try {
            Object displayInfo = manager.getClass().getMethod("getDisplayInfo", int.class).invoke(manager, 0);
            Class<?> cls = displayInfo.getClass();
            // width and height already take the rotation into account
            int width = cls.getDeclaredField("appWidth").getInt(displayInfo);
            int height = cls.getDeclaredField("appHeight").getInt(displayInfo);
            int rotation = cls.getDeclaredField("rotation").getInt(displayInfo);
            return new DisplayInfo(new Point(width, height), rotation);
        } catch (Exception e) {
            throw new AssertionError(e);
        }
    }

    public Bitmap screenshot() throws Exception {
        String surfaceClassName;
        Bitmap b;
        //Point size = SurfaceControlVirtualDisplayFactory.getCurrentDisplaySize(false);
        DisplayInfo displayInfo = getDisplayInfo();
        if (Build.VERSION.SDK_INT <= 17) {
            surfaceClassName = "android.view.Surface";
        } else {
            surfaceClassName = "android.view.SurfaceControl";
        }
        if(Build.VERSION.SDK_INT > 27){
            Rect rect = new Rect(0, 0, 0, 0);
            int rotation = 0;
            int screenWidth = displayInfo.getSize().x;
            int screenHeight = displayInfo.getSize().y;
            Bitmap bb = (Bitmap) Class.forName(surfaceClassName).getDeclaredMethod("screenshot",  new Class[]{Rect.class, Integer.TYPE, Integer.TYPE, Integer.TYPE })
                    .invoke(null, new Object[]{rect, screenWidth, screenHeight, rotation});
            b = bb.copy(Bitmap.Config.ARGB_8888, true);
        }else{
            b = (Bitmap) Class.forName(surfaceClassName).getDeclaredMethod("screenshot", new Class[]{Integer.TYPE, Integer.TYPE}).invoke(null, new Object[]{Integer.valueOf(displayInfo.getSize().x), Integer.valueOf(displayInfo.getSize().y)});
        }
        //TODO 当前没有没有设置监听rotation
//        int rotation = (int)manager.getClass().getMethod("getRotation").invoke(manager);
//        if (rotation == 0) {
//            return b;
//        }
//        Matrix m = new Matrix();
//        if (rotation == 1) {
//            m.postRotate(-90.0f);
//        } else if (rotation == 2) {
//            m.postRotate(-180.0f);
//        } else if (rotation == 3) {
//            m.postRotate(-270.0f);
//        }
//        return Bitmap.createBitmap(b, 0, 0, displayInfo.getSize().x, displayInfo.getSize().y, m, false);
        return b;
    }


    @RequiresApi(api = Build.VERSION_CODES.KITKAT)
    public Bitmap screenshot2() {

        IBinder display = createDisplay();

        int screenWidth = getDisplayInfo().getSize().x;
        int screenHeight = getDisplayInfo().getSize().y;

        ImageReader imageReader = ImageReader.newInstance(
                screenWidth,
                screenHeight,
                PixelFormat.RGBA_8888,
                1);

        Rect deviceRect = new Rect(0, 0, screenWidth, screenHeight);
        Rect displayRect = new Rect(0, 0, screenWidth, screenHeight);
        setDisplaySurface(display, imageReader.getSurface(), deviceRect, displayRect);

        //这里延迟一秒等待图像生成完成
        SystemClock.sleep(1000);

        Image image = imageReader.acquireLatestImage();
        int imageWidth = image.getWidth();
        int imageHeight = image.getHeight();
        final Image.Plane[] planes = image.getPlanes();
        final ByteBuffer buffer = planes[0].getBuffer();
        //每个像素的间距
        int pixelStride = planes[0].getPixelStride();
        //总的间距
        int rowStride = planes[0].getRowStride();
        int rowPadding = rowStride - pixelStride * imageWidth;
        Bitmap bitmap = Bitmap.createBitmap(imageWidth + rowPadding / pixelStride, imageHeight,
                Bitmap.Config.ARGB_8888);//虽然这个色彩比较费内存但是 兼容性更好
        bitmap.copyPixelsFromBuffer(buffer);
        bitmap = Bitmap.createBitmap(bitmap, 0, 0, imageWidth, imageHeight);

        //资源回收
        image.close();
        imageReader.close();
        destroyDisplay(display);

        return bitmap;
    }

    private static void setDisplaySurface(IBinder display, Surface surface, Rect deviceRect, Rect displayRect) {
        SurfaceControl.openTransaction();
        try {
            SurfaceControl.setDisplaySurface(display, surface);
            SurfaceControl.setDisplayProjection(display, 0, deviceRect, displayRect);
            SurfaceControl.setDisplayLayerStack(display, 0);
        } finally {
            SurfaceControl.closeTransaction();
        }
    }

    private static IBinder createDisplay() {
        return SurfaceControl.createDisplay("touchbot", true);
    }

    private static void destroyDisplay(IBinder display) {
        SurfaceControl.destroyDisplay(display);
    }

}
