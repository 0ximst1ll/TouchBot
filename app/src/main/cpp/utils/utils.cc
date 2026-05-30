//
// Created by Developer on 2020-03-01.
//
#include <sys/system_properties.h>
#include <string.h>
#include <stdio.h>
#include <stdlib.h>
#include <logging.h>
#include "jni_wrapper.h"

int bytes_to_int( unsigned char* bytes, int size ){
    int a;

    a = bytes[2] & 0xFF;

    a |= ( (bytes[1] << 8) & 0xFF00);

    a |= ( (bytes[0] << 16) & 0xFF0000);

    /* a |= ((bytes[3] << 24) & 0xFF000000); */

    return(a);
}

int buff2str(unsigned char* src, int src_len, unsigned char* dest) {
    int i;
    for (i = 0; i < src_len; i++) {
        char tmp[3] = {0};
        sprintf(tmp, "%x", *(src + i));
        if (strlen(tmp) == 1) {
            strcat((char*)dest, "0");
            strncat((char*)dest, tmp, 1);
        } else if (strlen(tmp) == 2) {
            strncat((char*)dest, tmp, 2);
        } else {
            strcat((char*)dest, "00");
        }
    }
    return i * 2;
}

// hexadecimal display data
void hex_dump(const char* trip_str, const char* src, const int src_len) {
    if (trip_str != NULL) {
        LOGD("%s", trip_str);
    }
    size_t buff_size = src_len * 2;
    //TODO asan检测到bug
    unsigned char* tmp = (unsigned char*)malloc(buff_size + 1);
    memset(tmp, 0, buff_size);
    buff2str((unsigned char*)src, src_len, tmp);
    // cout << tmp << endl;
    LOGD("%s", tmp);
    free(tmp);
}

char* jbytearray_to_cstr(JNIEnv* env, jbyteArray java_bytes) {
    int bytes_size = (int)env->GetArrayLength(java_bytes);
    char* data = new char[bytes_size + 1];
    env->GetByteArrayRegion(java_bytes, 0, bytes_size, reinterpret_cast<jbyte*>(data));
    data[bytes_size] = '\0';
    return data;
}
