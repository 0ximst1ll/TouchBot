//
// Created by Developer on 2018/8/8.
//

#ifndef APKSHELL_JNI_WRAPPER_H
#define APKSHELL_JNI_WRAPPER_H
#include <jni.h>
#include <stdarg.h>

jvalue JWP_CallStaticMethodByName(JNIEnv* env, jboolean* hasException, const char* class_name, const char* name,
                                  const char* signature, ...);
jvalue JWP_CallMethodByName(JNIEnv* env, jboolean* hasException, jobject obj, const char* name, const char* signature,
                            ...);

jvalue JWP_CallMethodByNameV(JNIEnv* env, jboolean* hasException, jobject obj, const char* name, const char* signature,
                             va_list args);

jobject JWP_NewObjectByName(JNIEnv* env, const char* class_name, const char* constructor_sig, ...);

jclass JWP_ClassObject(JNIEnv* env);

void* JWP_GetEnv(JavaVM* vm, jint version);

jint JWP_IsInstanceOfByName(JNIEnv* env, jobject object, char* classname);

jboolean JWP_Equals(JNIEnv* env, jobject object1, jobject object2);

jvalue JWP_GetFieldByName(JNIEnv* env, jboolean* hasException, jobject obj, const char* name, const char* signature);

void JWP_SetFieldByName(JNIEnv* env, jboolean* hasException, jobject obj, const char* name, const char* signature, ...);

jvalue JWP_GetStaticFieldByName(JNIEnv* env, jboolean* hasException, const char* classname, const char* name,
                                const char* signature);

void JWP_SetStaticFieldByName(JNIEnv* env, jboolean* hasException, const char* classname, const char* name,
                              const char* signature, ...);

#endif  // APKSHELL_JNI_WRAPPER_H
