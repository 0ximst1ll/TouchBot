//
// Created by Developer on 2020-02-23.
//

#ifndef TOUCHBOT_CONTROL_H
#define TOUCHBOT_CONTROL_H

#include <string>
#include <lua.hpp>
#include "message.h"

namespace tbot{
    class Control{
    public:

        bool scaled;

        float wratio;

        float hratio;

        static Control* shared();

        void startRecord(string path);

        void stopRecord();

        void runLua(void* path);

        void stopRun();

        void sleepOver();

        void sleepWait(int msec);

        int openLua();

        int get_fd();

        bool get_script_stop();

        bool get_running();

        bool get_recording();

        int initDev();

        void setScale(float w, float h);

        void setLuaPath(lua_State* L, const char* path);

    private:
        Control();
        //TODO 析构自动调用
        ~Control();

        //禁止外部赋值
        Control(const Control &signal);
        const Control &operator=(const Control &signal);

    private:
        static Control* m_instance;

        bool recording = false;

        bool running = false;

        lua_State* _lua_state;

        int m_msleep_wait_pdes[2];

        //输入设备的fd
        int input_fd;

        //设置脚本停止
        bool script_set_stop = false;
    };
}



#endif //TOUCHBOT_CONTROL_H
