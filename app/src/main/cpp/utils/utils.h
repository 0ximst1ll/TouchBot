//
// Created by Developer on 2020-03-01.
//

#ifndef TOUCHBOT_UTILS_H
#define TOUCHBOT_UTILS_H

#include <jni.h>

int bytes_to_int( unsigned char* bytes, int size );

int get_sdk_ver();

const char* get_package_name(JNIEnv* env, jobject ctx);

void hex_dump(const char* trip_str, const char* src, const int src_len);

char* jbytearray_to_cstr(JNIEnv* env, jbyteArray java_bytes);

#endif //TOUCHBOT_UTILS_H
