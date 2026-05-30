//
// Created by Developer on 2020-03-01.
//

#include <fcntl.h>
#include <sys/ioctl.h>
#include <linux/fb.h>
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <unistd.h>
#include <cmath>
#include <condition_variable>
#include <chrono>
#include <future>
#include <iostream>
#include <mutex>
#include <thread>
#include <android/bitmap.h>
#include <vector>
#include <linux/mman.h>
#include <sys/mman.h>

#include "screen.h"
#include "utils/logging.h"
#include "utils/utils.h"
#include "utils/jni_wrapper.h"
#include "control.h"
#include "common.h"
#include "lodepng/lodepng.h"
#include "myfb.h"


using std::vector;


//static int
//try_get_framebuffer_display_info(uint32_t displayId, Minicap::DisplayInfo* info) {
//    char path[64];
//    sprintf(path, "/dev/graphics/fb%d", displayId);
//
//    int fd = open(path, O_RDONLY);
//    if (fd < 0) {
//        LOGD("Cannot open %s", path);
//        return -1;
//    }
//
//    fb_var_screeninfo vinfo;
//    if (ioctl(fd, FBIOGET_VSCREENINFO, &vinfo) < 0) {
//        close(fd);
//        LOGD("Cannot get FBIOGET_VSCREENINFO of %s", path);
//        return -1;
//    }
//
//    info->width = vinfo.xres;
//    info->height = vinfo.yres;
//    info->orientation = vinfo.rotate;
//    info->xdpi = static_cast<float>(vinfo.xres) / static_cast<float>(vinfo.width) * 25.4;
//    info->ydpi = static_cast<float>(vinfo.yres) / static_cast<float>(vinfo.height) * 25.4;
//    info->size = std::sqrt(
//            (static_cast<float>(vinfo.width) * static_cast<float>(vinfo.width)) +
//            (static_cast<float>(vinfo.height) * static_cast<float>(vinfo.height))) / 25.4;
//    info->density = std::sqrt(
//            (static_cast<float>(vinfo.xres) * static_cast<float>(vinfo.xres)) +
//            (static_cast<float>(vinfo.yres) * static_cast<float>(vinfo.yres))) / info->size;
//    info->secure = false;
//    info->fps = 0;
//
//    close(fd);
//
//    return 0;
//}

extern JavaVM* jvm;

static struct fb_var_screeninfo vi;

//TODO 封装到类
int screen_width = 0;
int screen_height = 0;

namespace tbot{

    double color_distance(int r1, int g1, int b1, int r2, int g2, int b2){
        int rmean = (r1 + r2 ) / 2;
        int r = r1 - r2;
        int g = g1 - g2;
        int b = b1 - b2;
        //math.sqrt((2+rmean/256)*(R**2)+4*(G**2)+(2+(255-rmean)/256)*(B**2))
        //double delta = pow((2+rmean/256) * pow(r,2) + 4 * pow(g, 2) + (2+(255-rmean)/256)*pow(b, 2),0.5);
        double delta = sqrt((((512+rmean)*r*r)>>8) + 4*g*g + (((767-rmean)*b*b)>>8));
        return delta;
    }

    int Screen::getHeight(){
        int h = 0;

        if(screen_height > 0){
            return screen_height;
        }

        JNIEnv *jniEnv = NULL;
        jvm->AttachCurrentThread(&jniEnv, NULL);
        jvm->GetEnv((void **) &jniEnv, JNI_VERSION_1_4);

        if (jniEnv == NULL){
            return -1;
        }
        h = JWP_CallStaticMethodByName(jniEnv, nullptr, "com/lxyxlx/touchbot/Input", "getScreenHeight", "()I").i;

        return h;
    };

    int Screen::getWidth(){
        int w = 0;

        if(screen_width > 0){
            return screen_width;
        }

        JNIEnv *jniEnv = NULL;
        jvm->AttachCurrentThread(&jniEnv, NULL);
        jvm->GetEnv((void **) &jniEnv, JNI_VERSION_1_4);

        if (jniEnv == NULL){
            return -1;
        }
        w = JWP_CallStaticMethodByName(jniEnv, nullptr, "com/lxyxlx/touchbot/Input", "getScreenWidth", "()I").i;

        return w;
    };

    void Screen::init(){
        screen_height = getHeight();
        screen_width = getWidth();
    }

    //TODO 旋转
    int Screen::getColor(int x, int y) {

//        JNIEnv *jniEnv = NULL;
//        jvm->AttachCurrentThread(&jniEnv, NULL);
//        jvm->GetEnv((void **) &jniEnv, JNI_VERSION_1_4);
//
//        if (jniEnv == NULL)
//            return -1;
//        //映射类
//        jclass jtools = jniEnv->FindClass("com/lxyxlx/touchbot/Input");
//        if (jtools == NULL)
//            return -1;
//
//        //映射静态方法
//        //输入文字
//        jmethodID callfunc = jniEnv->GetStaticMethodID(jtools, "screenshot", "()Landroid/graphics/Bitmap;");
//        if (callfunc == NULL) {
//            jniEnv->DeleteLocalRef(jtools);
//            return -1;
//        }
//        //调用方法
//        jobject  bitmap = jniEnv->CallStaticObjectMethod(jtools, callfunc);
//
//        if(bitmap == nullptr){
//            LOGE("screenshot failed.");
//            return -1;
//        }
//
//        //用AndroidBitmap_lockPixels有问题，这里直接用JNI操作
//        int color = JWP_CallMethodByName(jniEnv, nullptr, bitmap, "getPixel", "(II)I", x, y).i;
//        LOGI("color: %x", color);
//
//        jniEnv->DeleteLocalRef(jtools);
//        jniEnv->DeleteLocalRef(bitmap);
//        jvm->DetachCurrentThread();
//        return color;

        char* screen = updateScreen();

        if(screen == nullptr){
            return -1;
        }

        int w = getWidth();

        uint32_t* pixel = (uint32_t *) screen;
        uint32_t color = pixel[w * y + x];

        //大端word order和byte order一致
        //小端word order和byte order相反
        //ANDROID_BITMAP_FORMAT_RGBA_8888，字节序是RGBA，在C转成整型为ABGR，为了让结果正确，需要将字节序转成BGRA
        uint8_t* p = (uint8_t*)&color;
        //交换
        p[0] ^= p[2];
        p[2] ^= p[0];
        p[0] ^= p[2];

        free(screen);

        return color;
    }

    bool Screen::isColor(int x, int y, int color, int accuracy){

        int R, G, B;
        unsigned char rgbx_input[3];

        if ( color <= 0xFFFFFF )
        {
            //ARGB
            rgbx_input[0]	= ((color & 0xFF0000) >> 16);
            rgbx_input[1]	= ((color & 0x00FF00) >> 8);
            rgbx_input[2]	= (color & 0x0000FF);
            //LOGI( "rgbx_user:%x %x %x", rgbx_input[0], rgbx_input[1], rgbx_input[2] );
        }

        //坐标缩放
        if(Control::shared()->scaled){
            x = (int)((float)x * Control::shared()->wratio);
            y = (int)((float)y * Control::shared()->hratio);
        }

        int screen_color = getColor(x, y);

        //用jni反射的方式就不会出现小端问题了
        R	= ((screen_color & 0xFF0000) >> 16);
        G	= ((screen_color & 0x00FF00) >> 8);
        B	= (screen_color& 0x0000FF);


        double delta = color_distance(R, G, B, rgbx_input[0], rgbx_input[1], rgbx_input[2]);
        double delta2 = (1 - ((float)accuracy / 100)) * 767;
//        LOGD("delta: %f, delta2: %d", delta, delta2);
        if(delta <= delta2){
            return true;
        }
        return false;
    }

    int Screen::getAppHeight(){
        int h = 0;
        JNIEnv *jniEnv = NULL;
        jvm->AttachCurrentThread(&jniEnv, NULL);
        jvm->GetEnv((void **) &jniEnv, JNI_VERSION_1_4);

        if (jniEnv == NULL){
            return -1;
        }
        h = JWP_CallStaticMethodByName(jniEnv, nullptr, "com/lxyxlx/touchbot/Input", "getAppHeight", "()I").i;

        return h;
    };

    int Screen::getAppWidth(){
        int h = 0;
        JNIEnv *jniEnv = NULL;
        jvm->AttachCurrentThread(&jniEnv, NULL);
        jvm->GetEnv((void **) &jniEnv, JNI_VERSION_1_4);

        if (jniEnv == NULL){
            return -1;
        }
        h = JWP_CallStaticMethodByName(jniEnv, nullptr, "com/lxyxlx/touchbot/Input", "getAppWidth", "()I").i;

        return h;
    };

    struct OffsetColor{
        int xoffset;
        int yoffset;
        int color;
    };

    //findMultiColorInRegionFuzzy(0x181F85, "29|1|0x00BBFE,103|-4| 0x0B6BBE,65|9|0x150972", 100, 0, 0, 639, 959);
    bool Screen::findMultiColorInRegionFuzzy(int color, const char* posandcolor, int degree, int x1, int y1, int x2, int y2, int* findx, int* findy) {
        int i,j;
        char* tmps;
        char* tmpss;
        vector<OffsetColor*> offsets;

        char delim[] = ",";
        char delim2[] = "|";
        tmps = strdup(posandcolor);
        if(strcmp(posandcolor, "") != 0) {

            for (char *token = strsep(&tmps, delim);
                 token != nullptr; token = strsep(&tmps, delim)) {
                struct OffsetColor *offset = new OffsetColor();
                tmpss = strdup(token);
                sscanf(strsep(&tmpss, delim2), "%d", &offset->xoffset);
                sscanf(strsep(&tmpss, delim2), "%d", &offset->yoffset);
                sscanf(strsep(&tmpss, delim2), "%x", &offset->color);
                offsets.push_back(offset);
            }
        }

        char* screen = updateScreen();

        if(screen == nullptr){
            return false;
        }

        uint32_t* pixel = (uint32_t *) screen;
        bool is_find = false;

        //TODO 越界判断
        for(i = x1; i < x2; i++){
            for(j = y1; j < y2; j++){
                if(isColor(i, j, color, degree, pixel)){
//                    //找到当前
                    for(auto offset : offsets){
                        if(!isColor(offset->xoffset + i, offset->yoffset + j, offset->color, degree, pixel)){
                            is_find = false;
                            break;
                        }
                        is_find = true;
                    }
                    if(is_find){
                        *findx = i;
                        *findy = j;
                        goto end;
                    }
                }

            }
        }
        end:

        free(screen);
        return is_find;

    }

    bool Screen::isColor(int x, int y, int color, int accuracy, uint32_t* pixel){
        int R, G, B;
        unsigned char rgbx_input[3];

        if ( color <= 0xFFFFFF )
        {
            //ARGB
            rgbx_input[0]	= ((color & 0xFF0000) >> 16);
            rgbx_input[1]	= ((color & 0x00FF00) >> 8);
            rgbx_input[2]	= (color & 0x0000FF);
        }

//        //坐标缩放
//        if(Control::shared()->scaled){
//            x = (int)((float)x * Control::shared()->wratio);
//            y = (int)((float)y * Control::shared()->hratio);
//        }

        int w = getWidth();

        int screen_color = pixel[w * y + x];

        uint8_t* p = (uint8_t*)&screen_color;
        //交换
        p[0] ^= p[2];
        p[2] ^= p[0];
        p[0] ^= p[2];

//        LOGD("x: %d, y: %d", x, y);

//        LOGD("color: %x, screen color: %x", color, screen_color);

        //用jni反射的方式就不会出现小端问题了
        R	= ((screen_color & 0xFF0000) >> 16);
        G	= ((screen_color & 0x00FF00) >> 8);
        B	= (screen_color& 0x0000FF);


        double delta = color_distance(R, G, B, rgbx_input[0], rgbx_input[1], rgbx_input[2]);
        double delta2 = (1 - ((float)accuracy / 100)) * 767;
//        LOGD("delta: %f, delta2: %f", delta, delta2);
        if(delta <= delta2){
            return true;
        }
        return false;
    }

    bool Screen::isRangeColor(int x, int y, int color, int accuracy, int x_offset, int y_offset){
        int i, j;
        bool is_find = false;

        //坐标缩放
        if(Control::shared()->scaled){
            x = (int)((float)x * Control::shared()->wratio);
            y = (int)((float)y * Control::shared()->hratio);
        }

        char* screen = updateScreen();

        if(screen == nullptr){
            return false;
        }

        uint32_t* pixel = (uint32_t *) screen;

        int w = getWidth();
        int h = getHeight();

        int x1 = (x - x_offset) > 0 ? x - x_offset : 0;
        int x2 = (x + x_offset) < w ? x + x_offset : w;

        int y1 = (y - y_offset) > 0 ? y - y_offset : 0;
        int y2 = (y + y_offset) < h ? y + y_offset : h;

        for(i = x1; i < x2; i++) {
            for (j = y1; j < y2; j++) {
                if (isColor(i, j, color, accuracy, pixel)) {
                    is_find = true;
                    goto end;
                }
            }
        }

        end:

        free(screen);
        return is_find;
    }

    //TODO 优化效率
    char* Screen::updateScreen() {

        JNIEnv *env = NULL;
        AndroidBitmapInfo info;
        char* buffer;
        char* copy_buffer = nullptr;
        jobject bitmap;

        jvm->AttachCurrentThread(&env, NULL);
        jvm->GetEnv((void **) &env, JNI_VERSION_1_4);

        if (env == NULL)
            return nullptr;

        bitmap = JWP_CallStaticMethodByName(env, nullptr, "com/lxyxlx/touchbot/Input", "screenshot", "()Landroid/graphics/Bitmap;").l;

        if(AndroidBitmap_getInfo(env, bitmap, &info) == ANDROID_BITMAP_RESULT_SUCCESS && AndroidBitmap_lockPixels(env, bitmap, (void**)&buffer) == ANDROID_BITMAP_RESULT_SUCCESS){
            //ARGB_8888 占4个字节
            size_t size = info.width * info.height * sizeof(uint32_t);
            copy_buffer = (char*)malloc(sizeof(char) * size);
            memcpy(copy_buffer, buffer, size);
            AndroidBitmap_unlockPixels(env, bitmap);
        }else {
//            int fd;
//
//            LOGD("screenshot failed, use fb0");
//            system("chmod 666 /dev/graphics/fb0");
//
//            fd = open("dev/graphics/fb0", O_RDWR);
//            if(fd < 0){
//                LOGD("open /dev/graphics/fb0 failed");
//                goto end;
//            }
//            if ( ioctl( fd, FBIOGET_VSCREENINFO, &vi ) < 0 ){
//                LOGD( "Enter failed 3" );
//                close(fd);
//                goto end;
//            }
//
//            unsigned bytespp = vi.bits_per_pixel / 8;
//
//            LOGD("bytespp: %d", bytespp);
//
//            //int width	= vi.xres;
//            //int height	= vi.yres;
//
////            bytespp = fb->vi.bits_per_pixel / 8;
////
////            /* HACK: for several of our 3d cores a specific alignment
////            * is required so the start of the fb may not be an integer number of lines
////            * from the base.  As a result we are storing the additional offset in
////            * xoffset. This is not the correct usage for xoffset, it should be added
////            * to each line, not just once at the beginning */
////            offset = fb->vi.xoffset * bytespp;
////            offset += fb->vi.xres * fb->vi.yoffset * bytespp;
////            bits = fb->bits + offset / sizeof(*fb->bits);
//
//
//            size_t virtual_size = vi.xres_virtual * vi.yres_virtual * bytespp;
//
//            LOGD("xres_virtual: %d", vi.xres_virtual);
//            LOGD("yres_virtual: %d", vi.yres_virtual);
//
//            //size_t  size = width * height * sizeof(uint32_t);
//            //copy_buffer = new char[size];
//            copy_buffer = (char*)mmap(0, virtual_size, PROT_READ, MAP_SHARED, fd, 0);
//            if(copy_buffer == MAP_FAILED){
//                LOGD("fb0 mmap failed");
//            }
//            close(fd);

            LOGD("screenshot plan b");
            bitmap = JWP_CallStaticMethodByName(env, nullptr, "com/lxyxlx/touchbot/Input",
                                                        "screenshot2",
                                                        "()Landroid/graphics/Bitmap;").l;

            if (AndroidBitmap_getInfo(env, bitmap, &info) == ANDROID_BITMAP_RESULT_SUCCESS &&
                AndroidBitmap_lockPixels(env, bitmap, (void **) &buffer) ==
                ANDROID_BITMAP_RESULT_SUCCESS) {
                //ARGB_8888 占4个字节
                size_t size = info.width * info.height * sizeof(uint32_t);
                copy_buffer = (char*)malloc(sizeof(char) * size);
                memcpy(copy_buffer, buffer, size);
                AndroidBitmap_unlockPixels(env, bitmap);
            }
        }

        end:
        env->DeleteLocalRef(bitmap);
        jvm->DetachCurrentThread();

        return copy_buffer;
    }

    //TODO JAVA版本
    int Screen::snapshot(const char* name, int x1, int y1, int x2, int y2) {

        unsigned error;
        unsigned char* png;
        size_t pngsize;
        LodePNGState state;

        int result = -1;
        //最长路径
        char path[256] = {0};

        sprintf(path, "%s%s", SCREENSHOT_PATH, name);

        int imgw = x2 - x1;
        int imgh = y2 - y1;


        if(imgw < 0 || imgh < 0){
            return result;
        }

        int w = getWidth();
        int h = getHeight();

        if(x1 > w || x2 > w || y1 > h || y2 > h){
            return result;
        }

        //LOGD("x1, y1: %d, %d, x2, y2: %d, %d", x1, y1, x2, y2);

        lodepng_state_init(&state);
        /*optionally customize the state*/

        char* screen = updateScreen();

        if(screen == nullptr){
            return result;
        }

        char* part_screen = (char*)malloc(sizeof(char) * imgw * imgh * sizeof(uint32_t));

        for(int j = y1; j < y2; j++){
            memcpy(part_screen + 4 * imgw * (j - y1), screen + 4 * (w * j + x1), 4 * imgw);
        }

        error = lodepng_encode(&png, &pngsize, (uint8_t*)part_screen, imgw, imgh, &state);
        if(!error) lodepng_save_file(png, pngsize, path);

        /*if there's an error, display it*/
        //if(error) printf("error %u: %s\n", error, lodepng_error_text(error));
        if(!error){
            result = 0;
        }

        lodepng_state_cleanup(&state);
        free(png);

//        FILE *fp = fopen(path, "wb");
//        svpng(fp, imgw, imgh, (uint8_t*)part_screen, 1);
//        fclose(fp);
        free(screen);
        free(part_screen);
        return result;
    }

    bool Screen::cmpColor(int color1, int color2, int accuracy){
        int R1, G1, B1;
        int R2, G2, B2;


        R1	= ((color1 & 0xFF0000) >> 16);
        G1	= ((color1 & 0x00FF00) >> 8);
        B1	= (color1& 0x0000FF);


        R2	= ((color2 & 0xFF0000) >> 16);
        G2	= ((color2 & 0x00FF00) >> 8);
        B2	= (color2 & 0x0000FF);

        double delta = color_distance(R1, G1, B1, R2, G2, B2);
        double delta2 = (1 - ((float)accuracy / 100)) * 767;
        if(delta <= delta2){
            return true;
        }
        return false;
    }

    //TODO 二值化找图
    int Screen::findImageInRegionFuzzy(const char* name, int degree, int x1, int y1, int x2, int y2, int* findx, int* findy){
        unsigned error;
        unsigned char* image = 0;
        unsigned int image_w, image_h;
        unsigned char* png = 0;
        size_t pngsize;
        LodePNGState state;
        int i,j;

        //最长路径
        char path[256] = {0};

        sprintf(path, "%s%s", RES_PATH, name);

        int region_w = x2 - x1;
        int region_h = y2 - y1;

        if(region_w < 0 || region_h < 0){
            return -1;
        }

        int w = getWidth();
        int h = getHeight();

        if(x1 > w || x2 > w || y1 > h || y2 > h){
            return -1;
        }

        //解码png
        lodepng_state_init(&state);
        /*optionally customize the state*/

        error = lodepng_load_file(&png, &pngsize, path);
        if(!error) error = lodepng_decode(&image, &image_w, &image_h, &state, png, pngsize);


        //if(error) printf("error %u: %s\n", error, lodepng_error_text(error));
        if(error) {
            LOGD("error %u: %s\n", error, lodepng_error_text(error));
            free(png);
            return -1;
        }

        free(png);

        /*use image here*/
        /*state contains extra information about the PNG such as text chunks, ...*/

        //hex_dump("image:", (const char*)(image+700), 200);

        //截取屏幕
        char* screen = updateScreen();

        if(screen == nullptr){
            return -1;
        }

        char* part_screen = (char*)malloc(sizeof(char) * region_w * region_h * sizeof(uint32_t));

        for(j = y1; j < y2; j++){
            memcpy(part_screen + 4 * region_w * (j - y1), screen + 4 * (w * j + x1), 4 * region_w);
        }

        bool is_find = false;

        int	out_x;
        int	out_y;
        int	inner_x;
        int	inner_y;
        int inner_rgb;
        int outer_rgb;

        uint32_t* image_pixel = (uint32_t*)image;
        uint32_t* screen_pixel = (uint32_t*)part_screen;
        for(out_x =0; out_x < region_w - image_w; out_x++){
            for(out_y = 0; out_y < region_h - image_h; out_y++){
                for(inner_x = 0; inner_x < image_w; inner_x++){
                    for(inner_y=0; inner_y< image_h; inner_y++){
                        //都是RGBA序
                        inner_rgb = image_pixel[inner_y * image_w + inner_x];
                        outer_rgb = screen_pixel[(inner_y + out_y) * region_w + (inner_x + out_x)];
                        if(!cmpColor(inner_rgb, outer_rgb, degree)){
                            is_find = false;
                            goto not_found;
                        }
                        is_find = true;
                    }
                }
                if(is_find){
                    *findx = out_x + x1;
                    *findy = out_y + y1;
                    goto end;
                }
                not_found:
                continue;
            }
        }
        end:
        free(screen);
        free(part_screen);
        lodepng_state_cleanup(&state);
        free(image);
        return 0;
    }
}
