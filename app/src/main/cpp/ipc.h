//
// Created by Developer on 2020-02-23.
//

#ifndef TOUCHBOT_IPC_H
#define TOUCHBOT_IPC_H

#include <jni.h>

namespace tbot{

    void set_local_socket_path(JNIEnv *env, jclass, jstring path);

    void local_server(JNIEnv *env, jclass, jstring path);

    char* local_client_send(const char* content);

}


#endif //TOUCHBOT_IPC_H
