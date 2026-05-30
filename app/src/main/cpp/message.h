//
// Created by Developer on 2020-02-23.
//

#ifndef TOUCHBOT_MESSAGE_H
#define TOUCHBOT_MESSAGE_H

#include <string>
#include "utils/logging.h"
#include "json.hpp"

using nlohmann::json;

using std::string;


#define ERROR_CODE -1
#define START_RECORD  1
#define STOP_RECORD  2
#define RUN_LUA  4
#define STOP_LUA  8
#define SET_PATH 32
#define KILL_SERVICE 64

#define CHECK_SERVICE 0x1000

#define TOAST 0x2000
#define RUNAPP 0x2001
#define DIALOG 0x2002


#define  START_RECORD_STR  "开始录制"
#define  STOP_RECORD_STR "录制结束"
#define  RUN_LUA_STR  "脚本开始运行"
#define  STOP_LUA_STR  "脚本结束运行"
#define  NOT_SET_LUA_PATH "请设置脚本路径"
#define  NOT_SET_RECORD_LUA_PATH  "请设置录制脚本保存路径"
#define  RECORD "当前正在录制"
#define  LUN_IS_RUN "当前正在运行"

namespace tbot{

    class Message {

    public:
        int flag;
        int type;
        string msg1;
        string msg2;
        string msg3;
        int width;
        int height;
        int x;
        int y;

        Message(){};

        Message(int type, string msg): flag(0), type(0), msg1(""), msg2(""), msg3(""), width(0), height(0), x(0), y(0){
            this->type = type;
            this->msg1 = msg;
        }

        //TODO 无法处理乱码
        string toJson() {
            string result;
            try {
                json json_bean;
                json_bean["flag"] = flag;
                json_bean["type"] = type;
                json_bean["msg1"] = msg1;
                json_bean["msg2"] = msg2;
                json_bean["msg3"] = msg3;
                json_bean["width"] = width;
                json_bean["height"] = height;
                json_bean["x"] = x;
                json_bean["y"] = y;
                result = json_bean.dump();
            }catch (nlohmann::detail::exception e){
               //TODO log to text
               LOGE("json parse error");
            }

            return result;
        }
    };

}

#endif //TOUCHBOT_MESSAGE_H
