//
// Created by Developer on 2020-03-02.
//

#include <string>
#include "static_tool.h"
#include "message.h"
#include "ipc.h"
#include "json.hpp"

using nlohmann::json;
using std::string;

namespace tbot{
    void StaticTool::toast(const char* content, int time) {
        Message* msg = new Message(TOAST, content);
        msg->width = time;

        string json = msg->toJson();
        //TODO 封装
        if(json.length()>0){
            local_client_send(json.c_str());
        }
    }

    void StaticTool::runApp(const char* content) {
        Message* msg = new Message(RUNAPP, content);

        string json = msg->toJson();
        //TODO 封装
        if(json.length()>0){
            local_client_send(json.c_str());
        }
    }

    void StaticTool::dialog(const char* content) {
        Message* msg = new Message(DIALOG, content);

        string json = msg->toJson();
        if(json.length()>0){
            local_client_send(json.c_str());
        }
    }

}