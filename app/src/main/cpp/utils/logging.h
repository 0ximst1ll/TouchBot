//
// Created by Developer on 2019-07-16.
//

#ifndef GAMEPROTOCOLDEMO_LOGGING_H
#define GAMEPROTOCOLDEMO_LOGGING_H

#include "android/log.h"

#define DEBUG

#define  TAG    "TOUCHBOT"

#ifdef DEBUG

#define LOGD(...) __android_log_print(ANDROID_LOG_DEBUG,  TAG, __VA_ARGS__)
#define LOGDT(T, ...) __android_log_print(ANDROID_LOG_DEBUG,  T, __VA_ARGS__)
#define LOGI(...) __android_log_print(ANDROID_LOG_INFO,  TAG, __VA_ARGS__)
#define LOGW(...) __android_log_print(ANDROID_LOG_WARN,  TAG, __VA_ARGS__)
#define LOGE(...) __android_log_print(ANDROID_LOG_ERROR, TAG, __VA_ARGS__)
#define LOGV(...) __android_log_print(ANDROID_LOG_VERBOSE, TAG, __VA_ARGS__)
#else
#define LOGD(...)
#define LOGDT(T, ...)
#define LOGI(...)
#define LOGW(...)
#define LOGE(...)
#define LOGV(...)
#endif

void log_file(const char* script, const char* content);

#endif //GAMEPROTOCOLDEMO_LOGGING_H
