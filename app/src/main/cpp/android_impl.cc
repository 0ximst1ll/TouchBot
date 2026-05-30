//
// Created by Developer on 2020-02-22.
//
#include <logging.h>
#include <string>
#include <string.h>
#include <jni.h>
#include <unistd.h>
#include "touch_input.h"

#include <lua.hpp>
#include <cstdlib>
#include <asm/fcntl.h>
#include <fcntl.h>

#include "android_impl.h"
#include "control.h"
#include "touch_input.h"
#include "ipc.h"
#include "static_tool.h"
#include "screen.h"
#include "device.h"
#include "utils/jni_wrapper.h"
#include "utils/utils.h"
#include "common.h"
#include "crypto/base64.h"

#include "curl/curl.h"

using std::string;

JavaVM *jvm;

#define _class_name "com/lxyxlx/touchbot/Input"


namespace tbot {

    /*清除所有记录的点*/
    void AndroidImpl::clearEvents() {
        JNIEnv *jniEnv = NULL;
        jvm->AttachCurrentThread(&jniEnv, NULL);
        jvm->GetEnv((void **) &jniEnv, JNI_VERSION_1_4);

        if (jniEnv == NULL)
            return;
        //映射类
        jclass jtools = jniEnv->FindClass(_class_name);
        if (jtools == NULL)
            return;

        //映射静态方法
        //输入文字
        jmethodID callfunc =
                jniEnv->GetStaticMethodID(jtools, "clearEvents", "()V");
        if (callfunc == NULL) {
            jniEnv->DeleteLocalRef(jtools);
            return;
        }
        //调用方法
        jniEnv->CallStaticVoidMethod(jtools, callfunc);
        jniEnv->DeleteLocalRef(jtools);
        jvm->DetachCurrentThread();
    }

    int AndroidImpl::touchDown(lua_State *L) {
        int idx = 0;
        int x = 0, y = 0;
        if (lua_gettop(L) == 0) {
            //没有写参数
            x = 0;
            y = 0;
        } else if (lua_gettop(L) == 2) {
            x = luaL_checknumber(L, 1);
            y = luaL_checknumber(L, 2);
        } else if (lua_gettop(L) == 3) {
            idx = luaL_checkinteger(L, 1);
            x = luaL_checknumber(L, 2);
            y = luaL_checknumber(L, 3);
        }

        if(Control::shared()->scaled){
            x = (int)((float)x * Control::shared()->wratio);
            y = (int)((float)y * Control::shared()->hratio);
        }

        JNIEnv *jniEnv = NULL;
        jvm->AttachCurrentThread(&jniEnv, NULL);
        jvm->GetEnv((void **) &jniEnv, JNI_VERSION_1_4);

        if (jniEnv == NULL)
            return -1;
        //映射类
        jclass jtools = jniEnv->FindClass(_class_name);
        if (jtools == NULL)
            return -1;

        //映射静态方法
        //输入文字
        jmethodID callfunc = jniEnv->GetStaticMethodID(jtools, "touchDown", "(III)V");
        if (callfunc == NULL) {
            jniEnv->DeleteLocalRef(jtools);
            return -1;
        }
        //调用方法
        jniEnv->CallStaticVoidMethod(jtools, callfunc, idx, x, y);
        jniEnv->DeleteLocalRef(jtools);
        jvm->DetachCurrentThread();
        return 0;
    }
    int AndroidImpl::touchMove(lua_State *L) {
        int idx = 0;
        int x = 0, y = 0;
        if (lua_gettop(L) == 0) {
            //没有写参数
            x = 0;
            y = 0;
        } else if (lua_gettop(L) == 2) {
            x = luaL_checknumber(L, 1);
            y = luaL_checknumber(L, 2);
        } else if (lua_gettop(L) == 3) {
            idx = luaL_checkinteger(L, 1);
            x = luaL_checknumber(L, 2);
            y = luaL_checknumber(L, 3);
        }

        JNIEnv *jniEnv = NULL;
        jvm->AttachCurrentThread(&jniEnv, NULL);
        jvm->GetEnv((void **) &jniEnv, JNI_VERSION_1_4);
        if (jniEnv == NULL)
            return -1;
        //映射类
        jclass jtools = jniEnv->FindClass(_class_name);
        if (jtools == NULL)
            return -1;

        //映射静态方法
        //输入文字
        jmethodID callfunc = jniEnv->GetStaticMethodID(jtools, "touchMove", "(III)V");
        if (callfunc == NULL) {
            jniEnv->DeleteLocalRef(jtools);
            return -1;
        }
        //调用方法
        jniEnv->CallStaticVoidMethod(jtools, callfunc, idx, x, y);
        jniEnv->DeleteLocalRef(jtools);
        jvm->DetachCurrentThread();

        return 0;
    }
    int AndroidImpl::touchUp(lua_State *L) {
        int idx = 0;
        int x = 0, y = 0;
        if (lua_gettop(L) == 0) {
            //没有写参数
            x = 0;
            y = 0;
        } else if (lua_gettop(L) == 2) {
            x = luaL_checknumber(L, 1);
            y = luaL_checknumber(L, 2);
        } else if (lua_gettop(L) == 3) {
            idx = luaL_checkinteger(L, 1);
            x = luaL_checknumber(L, 2);
            y = luaL_checknumber(L, 3);
        }

        JNIEnv *jniEnv = NULL;
        jvm->AttachCurrentThread(&jniEnv, NULL);
        jvm->GetEnv((void **) &jniEnv, JNI_VERSION_1_4);

        if (jniEnv == NULL)
            return -1;
        //映射类
        jclass jtools = jniEnv->FindClass(_class_name);
        if (jtools == NULL)
            return -1;

        //映射静态方法
        //输入文字
        jmethodID callfunc = jniEnv->GetStaticMethodID(jtools, "touchUp", "(III)V");
        if (callfunc == NULL) {
            jniEnv->DeleteLocalRef(jtools);
            return -1;
        }
        //调用方法
        jniEnv->CallStaticVoidMethod(jtools, callfunc, idx, x, y);
        jniEnv->DeleteLocalRef(jtools);
        jvm->DetachCurrentThread();
        return 0;
    }

    int AndroidImpl::touchInputDown(lua_State *L) {
        int idx = 0;
        int x = 0, y = 0;
        if (lua_gettop(L) == 0) {
            //没有写参数
            x = 0;
            y = 0;
        } else if (lua_gettop(L) == 2) {
            x = luaL_checknumber(L, 1);
            y = luaL_checknumber(L, 2);
        } else if (lua_gettop(L) == 3) {
            idx = luaL_checkinteger(L, 1);
            x = luaL_checknumber(L, 2);
            y = luaL_checknumber(L, 3);
        }

        TouchInput::touchInputDown(Control::shared()->get_fd(), idx, x, y);
        return 0;
    }
    int AndroidImpl::touchInputMove(lua_State *L) {
        int idx = 0;
        int x = 0, y = 0;
        if (lua_gettop(L) == 0) {
            //没有写参数
            x = 0;
            y = 0;
        } else if (lua_gettop(L) == 2) {
            x = luaL_checknumber(L, 1);
            y = luaL_checknumber(L, 2);
        } else if (lua_gettop(L) == 3) {
            idx = luaL_checkinteger(L, 1);
            x = luaL_checknumber(L, 2);
            y = luaL_checknumber(L, 3);
        }
        TouchInput::touchInputMove(Control::shared()->get_fd(), idx, x, y);
        return 0;
    }
    int AndroidImpl::touchInputUp(lua_State *L) {
        int idx = 0;
        int x = 0, y = 0;
        if (lua_gettop(L) == 0) {
            //没有写参数
            x = 0;
            y = 0;
        } else if (lua_gettop(L) == 2) {
            x = luaL_checknumber(L, 1);
            y = luaL_checknumber(L, 2);
        } else if (lua_gettop(L) == 3) {
            idx = luaL_checkinteger(L, 1);
            x = luaL_checknumber(L, 2);
            y = luaL_checknumber(L, 3);
        }
        TouchInput::touchInputUp(Control::shared()->get_fd(), idx, x, y);
        return 0;
    }

    int AndroidImpl::tap(lua_State *L) {
        int time = 0;
        int x = 0, y = 0;
        char cmd[64] = {0};
        if (lua_gettop(L) == 0) {
            return 0;
        } else if (lua_gettop(L) == 2) {
            x = luaL_checknumber(L, 1);
            y = luaL_checknumber(L, 2);
            if(Control::shared()->scaled){
                x = (int)((float)x * Control::shared()->wratio);
                y = (int)((float)y * Control::shared()->hratio);
            }
            sprintf(cmd, "input tap %d %d", x, y);
        } else if (lua_gettop(L) == 3) {
            x = luaL_checknumber(L, 1);
            y = luaL_checknumber(L, 2);
            time = luaL_checkinteger(L, 3);
            if(Control::shared()->scaled){
                x = (int)((float)x * Control::shared()->wratio);
                y = (int)((float)y * Control::shared()->hratio);
            }
            sprintf(cmd, "input swip %d %d %d %d %d", x, y, x, y, time);
        }

        FILE *pp = popen("su", "w"); //建立管道
        if (!pp) {
            return 0;
        }
        fputs(cmd, pp);
        pclose(pp); //关闭管道
        return 0;
    }


    int AndroidImpl::closeApp(lua_State *L) {

        if(lua_isstring(L, 1) == 0){
            LOGE("closeApp: not string");
            return 0;
        }

        const char* package_name = lua_tolstring(L, 1, 0);
        string cmd;
        cmd += "am force-stop " + string(package_name);
        system(cmd.c_str());
        return 0;
    }

    //TODO 多参数
    int AndroidImpl::runApp(lua_State *L) {

        if(lua_isstring(L, 1) == 0){
            LOGE("runApp: not string");
            return 0;
        }
        const char* package_name = lua_tolstring(L, 1, 0);
        if(Device::getSDkVer() > 27){
            StaticTool::runApp(package_name);
        }else{
            string cmd;
            cmd += "monkey -p " + string(package_name) + " 1";
            system(cmd.c_str());
        }

        return 0;
    }

    //TODO 适配高版本
    int AndroidImpl::switchApp(lua_State *L) {

        if(lua_isstring(L, 1) == 0){
            LOGE("runApp: not string");
            return 0;
        }
        const char* package_name = lua_tolstring(L, 1, 0);
        if(Device::getSDkVer() > 27){
        }else{
            string cmd;
            cmd += "monkey -p " + string(package_name) + " 1";
            system(cmd.c_str());
        }

        return 0;
    }


    //TODO 优化
    int AndroidImpl::appIsRunning(lua_State *L) {

        if(lua_isstring(L, 1) == 0){
            LOGE("not string");
            return 0;
        }

        const char* package_name = lua_tolstring(L, 1, 0);

        char* result = nullptr;
        if(package_name){
            FILE *pp = popen("dumpsys activity a   |grep TaskRecord{", "r"); //建立管道
            if (!pp) {
                return 0;
            }
            result = new char[0x2800];
            fread(result, 0x2800, 1, pp);
            if(result && strstr(result, package_name)){
                lua_pushnumber( L, 1);
            }else{
                lua_pushnumber( L, 0);
            }
            pclose(pp); //关闭管道
            delete[] result;
        }
        lua_pushnumber( L, 0);
        return 1;
    }

    //TODO 研究触动精灵方案
    int AndroidImpl::inputText(lua_State *L) {
        system("ime enable com.lxyxlx.touchbot/.IME");
        system("ime set com.lxyxlx.touchbot/.IME");
        if (lua_isstring( L, 1 ) == 0)
        {
            LOGE("inputText: not string");
            return 0;
        }
        const char* text = lua_tolstring( L, 1, 0 );
        string cmd;
        cmd += "am broadcast -a com.lxyxlx.touchbot.ACTION_INPUT_TEXT --es msg ";
        cmd += string(text);
        system(cmd.c_str());
        return 0;
    }

    int AndroidImpl::toast(lua_State *L) {
        int time = 0;
        if (lua_isstring( L, 1 ) == 0)
        {
            LOGE("toast: not string");
            return 0;
        }
        const char* text = lua_tolstring( L, 1, 0 );

        if(lua_isnumber(L, 2)){
            time = luaL_checknumber(L, 2);
        }

        StaticTool::toast(text, time);

        return 0;
    }

    //TODO 暂停
    int AndroidImpl::dialog(lua_State *L) {
        if (lua_isstring( L, 1 ) == 0)
        {
            LOGE("dialog: not string");
            return 0;
        }
        const char* text = lua_tolstring( L, 1, 0 );

        StaticTool::dialog(text);

        return 0;
    }

    //颜色相关
    int AndroidImpl::getColorRGB(lua_State *L) {
        int x=0, y=0;
        int R, G, B;
        if ( lua_isnumber( L, 1 ) && lua_isnumber( L, 2 ) )
        {
            x = luaL_checknumber( L, 1 );
            y = luaL_checknumber( L, 2 );
        }else{
            return 0;
        }

        int color = Screen::getColor(x, y);

        R	= ((color & 0xFF0000) >> 16);
        G	= ((color & 0x00FF00) >> 8);
        B	= (color & 0x0000FF);
        lua_pushinteger( L, R );
        lua_pushinteger( L, G );
        lua_pushinteger( L, B );
        return 3;
    }

    int AndroidImpl::getColor(lua_State *L) {
        int x=0, y=0;
        if ( lua_isnumber( L, 1 ) && lua_isnumber( L, 2 ) )
        {
            x = luaL_checknumber( L, 1 );
            y = luaL_checknumber( L, 2 );
        }else{
            return 0;
        }

        int color = Screen::getColor(x, y);

        lua_pushinteger( L, color );
        return 1;
    }

    int AndroidImpl::isColor(lua_State *L){
        int x,y;
        int color;
        //缺省为90
        int accuracy = 90;

        if (lua_gettop(L) == 3)
        {
            x = luaL_checknumber( L, 1 );
            y = luaL_checknumber( L, 2 );
            color = luaL_checknumber(L, 3);
        }else if(lua_gettop(L) == 4){
            x = luaL_checknumber( L, 1 );
            y = luaL_checknumber( L, 2 );
            color = luaL_checknumber(L, 3);
            accuracy = luaL_checknumber(L, 4);
        }else{
            return 0;
        }

        bool find = Screen::isColor(x, y, color, accuracy);

        //LOGD("find color: %d", find);

        lua_pushboolean(L, find);

        //返回值的数量
        return 1;
    }

    int AndroidImpl::isRangeColor(lua_State *L) {
        //isRangeColor
        int x,y;
        int color;
        //缺省为90
        int accuracy = 90;
        //默认range为5
        int x_offset = 5;
        int y_offset = 5;

        if (lua_gettop(L) == 3)
        {
            x = luaL_checknumber( L, 1 );
            y = luaL_checknumber( L, 2 );
            color = luaL_checknumber(L, 3);
        }else if(lua_gettop(L) == 4){
            x = luaL_checknumber( L, 1 );
            y = luaL_checknumber( L, 2 );
            color = luaL_checknumber(L, 3);
            accuracy = luaL_checknumber(L, 4);
        }else if(lua_gettop(L) == 6) {
            x = luaL_checknumber(L, 1);
            y = luaL_checknumber(L, 2);
            color = luaL_checknumber(L, 3);
            accuracy = luaL_checknumber(L, 4);
            x_offset = luaL_checknumber(L, 5);
            y_offset = luaL_checknumber(L, 6);
        }else{
            return 0;
        }

        bool find = Screen::isRangeColor(x, y, color, accuracy, x_offset, y_offset);
        lua_pushboolean(L, find);
        return 1;

    }


    //TODO 高级用法
    //x, y = findMultiColorInRegionFuzzy(color, posandcolor, degree, x1, y1, x2, y2);
    int AndroidImpl::findMultiColorInRegionFuzzy(lua_State *L){
        int color;
        const char* posandcolor;
        int degree;
        int x1,y1;
        int x2,y2;

        int findx = -1;
        int findy = -1;
        if(lua_gettop(L) != 7){
            return 0;
        }

        color = luaL_checknumber(L, 1);
        posandcolor = lua_tolstring(L, 2, 0);
        degree = luaL_checknumber(L, 3);
        x1 = luaL_checknumber(L, 4);
        y1 = luaL_checknumber(L, 5);
        x2 = luaL_checknumber(L, 6);
        y2 = luaL_checknumber(L, 7);

        if(Screen::findMultiColorInRegionFuzzy(color, posandcolor, degree, x1, y1, x2, y2, &findx, &findy)){
            lua_pushinteger(L, findx);
            lua_pushinteger(L, findy);
        }else{
            lua_pushinteger(L, -1);
            lua_pushinteger(L, -1);
        }

        return 2;
    }

    int AndroidImpl::getScreenSize(lua_State *L) {

        int w = Screen::getWidth();
        int h = Screen::getHeight();

        //LOGD("getScreenSize: %d, %d", w, h);

        lua_pushinteger(L, w);
        lua_pushinteger(L, h);
        return 2;

    }

    int AndroidImpl::getDisplaySize(lua_State *L) {

        int w = Screen::getAppWidth();
        int h = Screen::getAppHeight();

        //LOGD("getDisplaySize: %d, %d", w, h);

        lua_pushinteger(L, w);
        lua_pushinteger(L, h);
        return 2;

    }

    int AndroidImpl::setScreenScale(lua_State *L) {
        bool flag = false;
        float w = 1.0;
        float h = 1.0;
        if (lua_gettop(L) == 3)
        {
            flag = lua_toboolean(L, 1);
            w = luaL_checknumber(L, 2);
            h = luaL_checknumber(L, 3);
        }else{
            return 0;
        }

        if(flag){
            Control::shared()->scaled = flag;
            Control::shared()->wratio = 1.0;
            Control::shared()->hratio = 1.0;
            Control::shared()->setScale(w, h);
        }
        return 0;

    }

    int AndroidImpl::snapshot(lua_State *L) {
        const char* name;
        int x1 = 0, y1 = 0;
        int x2 = 0, y2 = 0;

        x2 = Screen::getWidth();
        y2 = Screen::getHeight();

        if (lua_gettop(L) == 1)
        {
            name = lua_tolstring(L, 1, 0);
        }else if(lua_gettop(L) == 5){
            name = lua_tolstring(L, 1, 0);
            x1 = luaL_checknumber(L, 2);
            y1 = luaL_checknumber(L, 3);
            x2 = luaL_checknumber(L, 4);
            y2 = luaL_checknumber(L, 5);
        }else{
            return 0;
        }

        Screen::snapshot(name, x1, y1, x2, y2);

        return 0;
    }

    int AndroidImpl::findImageInRegionFuzzy(lua_State *L) {
        const char* name;
        int degree = 90;
        int x1 = 0, y1 =0;
        int x2 = 0, y2 = 0;
        int findx = -1, findy = -1;

        if(lua_gettop(L) == 6) {
            name = lua_tolstring(L, 1, 0);
            degree = luaL_checknumber(L, 2);
            x1 = luaL_checknumber(L, 3);
            y1 = luaL_checknumber(L, 4);
            x2 = luaL_checknumber(L, 5);
            y2 = luaL_checknumber(L, 6);
            Screen::findImageInRegionFuzzy(name, degree, x1, y1, x2, y2, &findx, &findy);
        }

        lua_pushinteger(L, findx);
        lua_pushinteger(L, findy);
        return 2;
    }

    //lua堆栈是一个struct, 索引的方式可以是正数也可以是负数，正数索引1表示栈底，负数索引-1表示栈顶
    string traverse_table(lua_State *L, int index)
    {
        string params = "";
        lua_pushnil(L);
        // 现在的栈：-1 => nil; index => table
        while (lua_next(L, index))
        {
            // 现在的栈：-1 => value; -2 => key; index => table
            // 拷贝一份 key 到栈顶，然后对它做 lua_tostring 就不会改变原始的 key 值了
            lua_pushvalue(L, -2);
            // 现在的栈：-1 => key; -2 => value; -3 => key; index => table
            const char* key = lua_tostring(L, -1);
            const char* value = lua_tostring(L, -2);

            //LOGD("%s => %s\n", key, value);
            params.append(key);
            params.append("=");
            params.append(value);
            params.append("&");

            // 弹出 value 和拷贝的 key，留下原始的 key 作为下一次 lua_next 的参数
            lua_pop(L, 2);
            // 现在的栈：-1 => key; index => table
        }
        // 现在的栈：index => table （最后 lua_next 返回 0 的时候它已经把上一次留下的 key 给弹出了）
        // 所以栈已经恢复到进入这个函数时的状态
        //删除最后一个&
        if(params.back() == '&'){
            params.pop_back();
        }
        return params;
    }


    //TODO 在云机上会卡死, 换成libcurl
//    int AndroidImpl::httpPostForm(lua_State *L) {
//        const char* path;
//
//        if(lua_gettop(L) != 2) {
//            return 0;
//        }
//
//        path = lua_tolstring(L, 1, 0);
//        string params = traverse_table(L, 2);
//
//        LOGD("http post path: %s, params: %s", path, params.c_str());
//
//        JNIEnv *env = NULL;
//        jvm->AttachCurrentThread(&env, NULL);
//        jvm->GetEnv((void **) &env, JNI_VERSION_1_4);
//
//        jstring jpath = env->NewStringUTF(path);
//        jstring jparams = env->NewStringUTF(params.c_str());
//
//        jobject jresponse = (jstring)JWP_CallStaticMethodByName(env, nullptr, _class_name, "httpPostForm", "(Ljava/lang/String;Ljava/lang/String;)Lcom/lxyxlx/touchbot/HttpResponse;", jpath, jparams).l;
//
//        jint code = JWP_CallMethodByName(env, nullptr, jresponse, "getCode", "()I").i;
//        jstring jheader = (jstring)JWP_CallMethodByName(env, nullptr, jresponse, "getHeader", "()Ljava/lang/String;").l;
//        jstring jbody = (jstring)JWP_CallMethodByName(env, nullptr, jresponse, "getBody", "()Ljava/lang/String;").l;
//
//        const char* header = env->GetStringUTFChars(jheader, 0);
//        const char* body = env->GetStringUTFChars(jbody, 0);
//
//        LOGD("code: %d, header: %s, body: %s", code, header, body);
//
//        lua_pushinteger(L, code);
//        lua_pushstring(L, header);
//        lua_pushstring(L, body);
//
//        env->ReleaseStringUTFChars(jheader, header);
//        env->ReleaseStringUTFChars(jbody, body);
//        jvm->DetachCurrentThread();
//        return 3;
//    }


    size_t write_callback( void *ptr, size_t size, size_t nmemb, void *stream)
    {
        ((std::string*)stream)->append((char*)ptr, size * nmemb);
        return size * nmemb;
    }

    int AndroidImpl::httpPostForm(lua_State *L){
        CURL *curl = NULL;
        CURLcode ret;

        int status_code = -1;
        std::string response;

        const char* path;

        if(lua_gettop(L) != 2) {
            return 0;
        }

        path = lua_tolstring(L, 1, 0);
        string params = traverse_table(L, 2);

        LOGD("http post path: %s, params: %s", path, params.c_str());

        struct curl_slist *headers = NULL;
        //增加HTTP header
        headers = curl_slist_append(headers, "Content-Type:application/x-www-form-urlencoded");
        headers = curl_slist_append(headers, "charset:utf-8");

        curl = curl_easy_init();


        curl_easy_setopt(curl, CURLOPT_HTTPHEADER, headers);// 改协议头
        //不验证证书
        curl_easy_setopt(curl, CURLOPT_SSL_VERIFYPEER, 0L);
        curl_easy_setopt(curl, CURLOPT_TIMEOUT_MS, 5000);
        curl_easy_setopt(curl, CURLOPT_URL, path);
        curl_easy_setopt(curl, CURLOPT_POSTFIELDS, params.c_str());
        curl_easy_setopt(curl, CURLOPT_POSTFIELDSIZE, params.length());
        curl_easy_setopt(curl, CURLOPT_POST, 1);
        curl_easy_setopt(curl, CURLOPT_WRITEFUNCTION, write_callback);
        curl_easy_setopt(curl, CURLOPT_WRITEDATA, &response);
        ret = curl_easy_perform(curl);
        curl_easy_getinfo(curl, CURLINFO_RESPONSE_CODE, &status_code );

//        if (ret != CURLE_OK) {
//            //网络错误
//            curl_easy_cleanup(curl);
//        }

        /* free slist */
        curl_easy_cleanup(curl);

        lua_pushinteger(L, status_code);
        //目前没有header
        lua_pushstring(L, "");
        lua_pushstring(L, response.c_str());

        return 3;
    }


    int AndroidImpl::getUUID(lua_State *L) {
        char uuid[37] = {0};
        char uuid_path[256] = {0};
        int fd;

        sprintf(uuid_path, "%s/.uuid", CONFIG_PATH);

        fd = open(uuid_path, O_CREAT | O_RDWR, 0640, 0);
        if(fd >=0 ){
            int bytes = read(fd, uuid, 36);
            //读取失败
            if(bytes != 36 || strlen(uuid) != 36){
                int fd2 = open("/proc/sys/kernel/random/uuid", O_RDONLY);
                if(fd2 >= 0){
                    read(fd2, uuid, 36);
                    write(fd, uuid, 36);
                    close(fd2);
                }
            }
            close(fd);
        }else{
            LOGE("open %s failed", uuid_path);
        }

        lua_pushstring(L, uuid);

        return 1;
    }

    int AndroidImpl::aesEcb128Encrypt(lua_State *L) {

        if (lua_gettop(L) != 2) {
            return 0;
        }
        const char *plain_buf = lua_tolstring(L, 1, 0);
        const char *key = lua_tolstring(L, 2, 0);

        int plain_len = strlen(plain_buf);
        int key_len = strlen(key);

        JNIEnv *env = NULL;
        jvm->AttachCurrentThread(&env, NULL);
        jvm->GetEnv((void **) &env, JNI_VERSION_1_4);

        jbyte *by = (jbyte *) plain_buf;
        jbyteArray jarray = env->NewByteArray(plain_len);
        env->SetByteArrayRegion(jarray, 0, plain_len, by);

        jbyte *bky = (jbyte *) key;
        jbyteArray jkarray = env->NewByteArray(key_len);
        env->SetByteArrayRegion(jkarray, 0, key_len, bky);
        char* cipher_buf = nullptr;

        jbyteArray jcipher_buf = (jbyteArray)JWP_CallStaticMethodByName(env, nullptr, _class_name, "aesEcb128Encrypt", "([B[B)[B", jarray, jkarray).l;

        if(jcipher_buf != nullptr){
            cipher_buf = jbytearray_to_cstr(env, jcipher_buf);
        }
        lua_pushstring(L, cipher_buf);
        free(cipher_buf);
        jvm->DetachCurrentThread();
        return 1;
    }

    //text = ocrText(x1, y1, x2, y2, language);
    int AndroidImpl::ocrText(lua_State *L) {

        int x1;
        int y1;
        int x2;
        int y2;
        int language;
        const char* whitelist = nullptr;

        time_t t;

        t=time(NULL);

        if (lua_gettop(L) == 5) {
            x1 = luaL_checknumber(L, 1);
            y1 = luaL_checknumber(L, 2);
            x2 = luaL_checknumber(L, 3);
            y2 = luaL_checknumber(L, 4);
            language = luaL_checknumber(L, 5);
        }else if(lua_gettop(L) == 6){
            x1 = luaL_checknumber(L, 1);
            y1 = luaL_checknumber(L, 2);
            x2 = luaL_checknumber(L, 3);
            y2 = luaL_checknumber(L, 4);
            language = luaL_checknumber(L, 5);
            whitelist = lua_tolstring(L, 6, 0);
        }else{
            return 0;
        }

        JNIEnv *env = NULL;
        jvm->AttachCurrentThread(&env, NULL);
        jvm->GetEnv((void **) &env, JNI_VERSION_1_4);

        jstring jwhitelist = nullptr;
        if(whitelist != nullptr){
            jwhitelist = env->NewStringUTF(whitelist);
        }

        jstring jresult = (jstring)JWP_CallStaticMethodByName(env, nullptr, _class_name, "ocrText", "(IIIIILjava/lang/String;)Ljava/lang/String;", x1, y1, x2, y2, language, jwhitelist).l;

        const char* result = env->GetStringUTFChars(jresult, 0);

        lua_pushstring(L, result);

        jvm->DetachCurrentThread();
        env->ReleaseStringUTFChars(jresult, result);
        return 1;
    }

    int AndroidImpl::log(lua_State *L){

        if (lua_gettop(L) != 2) {
            return 0;
        }

        size_t msg_len;
        const char *msg = lua_tolstring(L, 1, &msg_len);
        const char *filename = lua_tolstring(L, 2, 0);

        char log_path[256] = {0};

        sprintf(log_path, "%s/%s.log", LOG_PATH, filename);

        FILE *fp;
        fp = fopen(log_path,"at");
        if(fp != nullptr){
            //fwrite(msg, msg_len, 1, fp);
            fprintf(fp, "%s\n", msg);
            fclose(fp);
        } else{
            LOGD("read log file failed");
        }

        return 0;
    }

}

