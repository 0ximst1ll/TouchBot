#include <jni.h>
#include <string>

#include "utils/logging.h"
#include "ipc.h"
#include "control.h"

#include "android_impl.h"

#define NELEM(x) ((int)(sizeof(x) / sizeof((x)[0])))

#define JNIREG_CLASS "com/lxyxlx/touchbot/NativeImpl"

extern JavaVM *jvm;

static JNINativeMethod method_table[] = {
        {"localServer", "(Ljava/lang/String;)V", (void*)tbot::local_server},
        {"setLocalSocketPath", "(Ljava/lang/String;)V", (void*)tbot::set_local_socket_path}
};

int register_natives(JNIEnv* env) {
    jclass clazz;
    clazz = env->FindClass(JNIREG_CLASS);
    if (clazz == 0) {
        return JNI_FALSE;
    }

    LOGI("gMethods  %s,%s,%p\n ", method_table[0].name, method_table[0].signature, method_table[0].fnPtr);
    if (env->RegisterNatives(clazz, method_table, NELEM(method_table)) < 0) {
        return JNI_FALSE;
    }

    return JNI_TRUE;
}


JNIEXPORT jint JNI_OnLoad(JavaVM* vm, void*) {
    JNIEnv* env = 0;
    jint result = -1;

    if (vm->GetEnv((void**)&env, JNI_VERSION_1_6) != JNI_OK) {
        return result;
    }

    int status = register_natives(env);
    if (!status) {
        LOGI("register call failed");
    }
    //初始化全局变量
    jvm = vm;

    return JNI_VERSION_1_6;
}