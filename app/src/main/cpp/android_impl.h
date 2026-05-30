//
// Created by Developer on 2020-02-24.
//

#ifndef TOUCHBOT_ANDROID_IMPL_H
#define TOUCHBOT_ANDROID_IMPL_H
#include <lua.hpp>
#include <mutex>

namespace tbot {
    class AndroidImpl {
    public:
        static void clearEvents();

        static int touchDown(lua_State *L);

        static int touchUp(lua_State *L);

        static int touchMove(lua_State *L);

        static int touchInputDown(lua_State *L);

        static int touchInputUp(lua_State *L);

        static int touchInputMove(lua_State *L);

        static int tap(lua_State *L);

        static int inputText(lua_State *L);

        static int runApp(lua_State *L);

        static int switchApp(lua_State *L);

        static int closeApp(lua_State *L);

        //
        static int appIsRunning(lua_State *L);

        static int toast(lua_State *L);

        static int dialog(lua_State *L);

        //颜色
        static int getColorRGB(lua_State *L);

        static int getColor(lua_State *L);

        static int isColor(lua_State *L);

        static int isRangeColor(lua_State *L);

        static int findMultiColorInRegionFuzzy(lua_State *L);

        static int getScreenSize(lua_State *L);

        static int getDisplaySize(lua_State *L);

        static int setScreenScale(lua_State *L);

        static int snapshot(lua_State *L);

        static int findImageInRegionFuzzy(lua_State *L);

        static int httpPostForm(lua_State *L);

        static int getUUID(lua_State *L);

        static int aesEcb128Encrypt(lua_State *L);

        static int ocrText(lua_State *L);

        static int log(lua_State *L);

    private:
    };
}

#endif //TOUCHBOT_ANDROID_IMPL_H
