//
// Created by Developer on 2020-02-23.
//

#include <logging.h>
#include <string.h>
#include <unistd.h>
#include <jni.h>

#include <string>

#include "cutils/sockets.h"
#include "json.hpp"
#include "message.h"
#include "common.h"
#include "device.h"
#include "control.h"
#include "getevent.h"

#include "ipc.h"
#include "screen.h"
#include "static_tool.h"

using nlohmann::json;

using std::string;

extern int wm_w;
extern int wm_h;

// app 接受路径
char *client_path;

namespace tbot {

    void *run_lua(void *path) {

        tbot::Control::shared()->runLua(path);

        pthread_detach(pthread_self());
        pthread_exit(NULL);

    }

    Message *handle_start_run(string path) {
        if (tbot::Control::shared()->get_running()) {
            return new Message(ERROR_CODE, LUN_IS_RUN);

        }
        if (tbot::Control::shared()->get_recording()) {
            return new Message(ERROR_CODE, RECORD);
        }
        // 先检测是否设置路径
        if (path.size() == 0) {
            return new Message(ERROR_CODE, NOT_SET_LUA_PATH);
        }
        //创建线运行程
        pthread_t pthread;
        char *buf = new char[path.size() + 1];
        memset(buf, 0, sizeof(buf));
        strcpy(buf, path.c_str());
        //创建线程
        int ret = pthread_create(&pthread, NULL, run_lua, buf);
        return new Message(RUN_LUA, RUN_LUA_STR);
    }

    Message *handle_stop_run() {
        tbot::Control::shared()->stopRun();
        return new Message(STOP_LUA, STOP_LUA_STR);
    }


    Message *handle_start_record(string path) {
        if (tbot::Control::shared()->get_recording()) {
            return new Message(ERROR_CODE, RECORD);
        }
        if (tbot::Control::shared()->get_running()) {
            return new Message(ERROR_CODE, LUN_IS_RUN);
        }
        if (path.size() == 0) return new Message(ERROR_CODE, NOT_SET_RECORD_LUA_PATH);

        tbot::Control::shared()->startRecord(path);

        return new Message(START_RECORD, START_RECORD_STR);
    }

    Message *handle_stop_record() {
        tbot::Control::shared()->stopRecord();
        return new Message(STOP_RECORD, STOP_RECORD_STR);
    }


/*解析 请求 */
    Message* parse_msg(char *request) {
        try {
            auto json_data = json::parse(request);

            if (json_data.find("type") != json_data.end() &&
                json_data.find("msg1") != json_data.end()) {
                int type = json_data["type"];
                string msg = json_data["msg1"];
                switch (type) {
                    case SET_PATH :
                        return nullptr;
                    case RUN_LUA:
                        return handle_start_run(msg);
                    case STOP_LUA:
                        return handle_stop_run();
                    case START_RECORD:
                        return handle_start_record(msg);
                    case STOP_RECORD:
                        return handle_stop_record();
                    case CHECK_SERVICE:
                        return new Message(CHECK_SERVICE, "服务启动成功");
                    case KILL_SERVICE: {
                        int pid = getpid();
                        char mypid[6];
                        sprintf(mypid, "%d", pid);
                        return new Message(KILL_SERVICE, string(mypid));
                    }
                    default:
                        return new Message(ERROR_CODE, "json内容不对");
                }
            } else {
                return new Message(-1, "无效的json");
            }

        } catch (json::parse_error) {
            LOGD("解析json失败");
            return new Message(ERROR_CODE, "无效的json");
        }
    }

/*处理socket 请求*/
    void *handle_request(void *param) {
        int socket = 0;
        memcpy(&socket, param, 4);
        LOGD("接收到网络请求(%d)\n", socket);
        char recv_char[1024];
        memset(recv_char, 0, 1024);
        int rlen = read(socket, recv_char, 1024);
        LOGD("receive = %s  %d ", recv_char, rlen);
        Message *msg = parse_msg(recv_char);
        //发送消息给UI
        local_client_send(msg->toJson().c_str());
        //TODO 消息定义
        //StaticTool::toast(msg->msg1.c_str(), 0);

        const char *ret = msg->toJson().c_str();
        //发送消息给发送方
        //TODO 返回的消息使用不同格式
        write(socket, ret, strlen(ret));
        //LOGD("response  = %s  ", ret, strlen(ret));

        delete(msg);
        close(socket);
        pthread_detach(pthread_self());
        pthread_exit(NULL);
        return NULL;
    }

//TODO 拆分
//启动本地服务 path = apk_path
    void local_server(JNIEnv *env, jclass, jstring path) {
        //先获取屏幕高宽
        tbot::Device::GetWmSize(wm_w, wm_h);

        // 开启线程录制脚本
        pthread_t bc_thread_id;
        //创建录制线程
        //TODO getevent_main封装
        int ret = pthread_create(&bc_thread_id, NULL, getevent_main, NULL);
        // 开启监听服务
        const char *cpath = env->GetStringUTFChars(path, 0);
        char pkg[strlen(cpath)];
        memset(pkg, 0, strlen(cpath));
        strcpy(pkg, cpath);
        env->ReleaseStringUTFChars(path, cpath);

        //初始化设备
        LOGD("初始化设备");
        tbot::Control::shared()->initDev();

        LOGD("初始化LocalServer");

        StaticTool::toast("服务启动成功", 0);
        int server_fd = socket_local_server(pkg, ANDROID_SOCKET_NAMESPACE_ABSTRACT, SOCK_STREAM);
        int s_fdListen = listen(server_fd, 4);
        while (true) {
            int socket = accept(server_fd, NULL, NULL);
            if (socket <= 0) continue;
            //服务线程
            pthread_t connect_thread_id;
            char data[4];
            memcpy(data, &socket, 4);
            //创建线程
            int ret = pthread_create(&connect_thread_id, NULL, handle_request, (void *) data);
            if (ret != 0) {
                LOGD("create connection pthread error!\n");
            }
        }
    }

/*
 * LocalSocket 客户端
 * client_path = file_path
 * 发送消息给UI进程
 *
*/
    char *local_client_send(const char* content) {
        int socket = socket_local_client(client_path, ANDROID_SOCKET_NAMESPACE_ABSTRACT,
                                         SOCK_STREAM);
        if (socket <= 0) {
            return NULL;
        }
        write(socket, content, strlen(content));
        shutdown(socket, SHUT_WR);
        char recv_char[1024];
        memset(recv_char, 0, 1024);
        int rlen = read(socket, recv_char, 1024);
        //LOGD(" localSocket rev = %s", recv_char);
        close(socket);
        return recv_char;
    }


    void set_local_socket_path(JNIEnv *env, jclass, jstring path) {
        const char *cpath = env->GetStringUTFChars(path, 0);
        client_path = (char *) malloc(strlen(cpath));
        memset(client_path, 0, strlen(cpath));
        strcpy(client_path, cpath);
        env->ReleaseStringUTFChars(path, cpath);
    }
}