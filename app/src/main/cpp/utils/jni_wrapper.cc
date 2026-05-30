//
// Created by Developer on 2018/8/8.
//

#include "jni_wrapper.h"
#include "logging.h"

jvalue JWP_CallStaticMethodByName(JNIEnv* env, jboolean* hasException, const char* class_name, const char* name,
                                  const char* signature, ...) {
    jclass clazz;
    jmethodID mid;
    va_list args;
    jvalue result;
    const char* p = signature;

    /* find out the return type */
    while (*p && *p != ')') p++;
    p++;

    result.i = 0;

    if (env->EnsureLocalCapacity(3) < 0) goto done2;

    clazz = env->FindClass(class_name);
    if (clazz == 0) goto done2;
    mid = env->GetStaticMethodID(clazz, name, signature);
    if (mid == 0) goto done1;
    va_start(args, signature);
    switch (*p) {
        case 'V':
            env->CallStaticVoidMethodV(clazz, mid, args);
            break;
        case '[':
        case 'L':
            result.l = env->CallStaticObjectMethodV(clazz, mid, args);
            break;
        case 'Z':
            result.z = env->CallStaticBooleanMethodV(clazz, mid, args);
            break;
        case 'B':
            result.b = env->CallStaticByteMethodV(clazz, mid, args);
            break;
        case 'C':
            result.c = env->CallStaticCharMethodV(clazz, mid, args);
            break;
        case 'S':
            result.s = env->CallStaticShortMethodV(clazz, mid, args);
            break;
        case 'I':
            result.i = env->CallStaticIntMethodV(clazz, mid, args);
            break;
        case 'J':
            result.j = env->CallStaticLongMethodV(clazz, mid, args);
            break;
        case 'F':
            result.f = env->CallStaticFloatMethodV(clazz, mid, args);
            break;
        case 'D':
            result.d = env->CallStaticDoubleMethodV(clazz, mid, args);
            break;
        default:
            env->FatalError("JWP_CallStaticMethodByName: illegal signature");
    }
    va_end(args);

done1:
    env->DeleteLocalRef(clazz);
done2:
    if (hasException) {
        *hasException = env->ExceptionCheck();
    }
    return result;
}

jvalue JWP_CallMethodByName(JNIEnv* env, jboolean* hasException, jobject obj, const char* name, const char* signature,
                            ...) {
    jvalue result;
    va_list args;

    va_start(args, signature);
    result = JWP_CallMethodByNameV(env, hasException, obj, name, signature, args);
    va_end(args);

    return result;
}

jvalue JWP_CallMethodByNameV(JNIEnv* env, jboolean* hasException, jobject obj, const char* name, const char* signature,
                             va_list args) {
    jclass clazz;
    jmethodID mid;
    jvalue result;
    const char* p = signature;

    /* find out the return type */
    while (*p && *p != ')') p++;
    p++;

    result.i = 0;

    if (env->EnsureLocalCapacity(3) < 0) goto done2;

    clazz = env->GetObjectClass(obj);
    mid = env->GetMethodID(clazz, name, signature);
    if (mid == 0) goto done1;

    switch (*p) {
        case 'V':
            env->CallVoidMethodV(obj, mid, args);
            break;
        case '[':
        case 'L':
            result.l = env->CallObjectMethodV(obj, mid, args);
            break;
        case 'Z':
            result.z = env->CallBooleanMethodV(obj, mid, args);
            break;
        case 'B':
            result.b = env->CallByteMethodV(obj, mid, args);
            break;
        case 'C':
            result.c = env->CallCharMethodV(obj, mid, args);
            break;
        case 'S':
            result.s = env->CallShortMethodV(obj, mid, args);
            break;
        case 'I':
            result.i = env->CallIntMethodV(obj, mid, args);
            break;
        case 'J':
            result.j = env->CallLongMethodV(obj, mid, args);
            break;
        case 'F':
            result.f = env->CallFloatMethodV(obj, mid, args);
            break;
        case 'D':
            result.d = env->CallDoubleMethodV(obj, mid, args);
            break;
        default:
            env->FatalError("JWP_CallMethodByNameV: illegal signature");
    }
done1:
    env->DeleteLocalRef(clazz);
done2:
    if (hasException) {
        *hasException = env->ExceptionCheck();
    }
    return result;
}

jobject JWP_NewObjectByName(JNIEnv* env, const char* class_name, const char* constructor_sig, ...) {
    jobject obj = NULL;

    jclass cls = 0;
    jmethodID cls_initMID;
    va_list args;

    if (env->EnsureLocalCapacity(2) < 0) goto done;

    cls = env->FindClass(class_name);
    if (cls == 0) {
        goto done;
    }
    cls_initMID = env->GetMethodID(cls, "<init>", constructor_sig);
    if (cls_initMID == NULL) {
        goto done;
    }
    va_start(args, constructor_sig);
    obj = env->NewObjectV(cls, cls_initMID, args);
    va_end(args);

done:
    //env->DeleteLocalRef(cls);
    if(env->ExceptionCheck()){
        env->ExceptionClear();
    }
    if(cls){
        env->DeleteLocalRef(cls);
    }

    return obj;
}

jclass JWP_ClassObject(JNIEnv* env) {
    static jclass cls = 0;
    if (cls == 0) {
        jclass c;
        if (env->EnsureLocalCapacity(1) < 0) return 0;
        c = env->FindClass("java/lang/Object");
        // error: assigning to 'jclass' (aka '_jclass *') from incompatible type 'jobject' (aka '_jobject *')
        cls = (jclass)env->NewGlobalRef(c);
        env->DeleteLocalRef(c);
    }
    return cls;
}

void* JWP_GetEnv(JavaVM* vm, jint version) {
    void* env;
    vm->GetEnv(&env, version);
    return env;
}

jint JWP_IsInstanceOfByName(JNIEnv* env, jobject object, char* classname) {
    jclass cls;
    if (env->EnsureLocalCapacity(1) < 0) return JNI_ERR;
    cls = env->FindClass(classname);
    if (cls != NULL) {
        jint result = env->IsInstanceOf(object, cls);
        env->DeleteLocalRef(cls);
        return result;
    }
    return JNI_ERR;
}

jboolean JWP_Equals(JNIEnv* env, jobject object1, jobject object2) {
    static jmethodID mid = NULL;
    if (mid == NULL) {
        mid = env->GetMethodID(JWP_ClassObject(env), "equals", "(Ljava/lang/Object;)Z");
    }
    return env->CallBooleanMethod(object1, mid, object2);
}

jvalue JWP_GetFieldByName(JNIEnv* env, jboolean* hasException, jobject obj, const char* name, const char* signature) {
    jclass cls;
    jfieldID fid;
    jvalue result;

    result.i = 0;

    if (env->EnsureLocalCapacity(3) < 0) goto done2;

    cls = env->GetObjectClass(obj);
    fid = env->GetFieldID(cls, name, signature);
    if (fid == 0) goto done1;

    switch (*signature) {
        case '[':
        case 'L':
            result.l = env->GetObjectField(obj, fid);
            break;
        case 'Z':
            result.z = env->GetBooleanField(obj, fid);
            break;
        case 'B':
            result.b = env->GetByteField(obj, fid);
            break;
        case 'C':
            result.c = env->GetCharField(obj, fid);
            break;
        case 'S':
            result.s = env->GetShortField(obj, fid);
            break;
        case 'I':
            result.i = env->GetIntField(obj, fid);
            break;
        case 'J':
            result.j = env->GetLongField(obj, fid);
            break;
        case 'F':
            result.f = env->GetFloatField(obj, fid);
            break;
        case 'D':
            result.d = env->GetDoubleField(obj, fid);
            break;

        default:
            env->FatalError("JWP_GetFieldByName: illegal signature");
    }

done1:
    env->DeleteLocalRef(cls);
done2:
    if (hasException) {
        *hasException = env->ExceptionCheck();
    }
    return result;
}

void JWP_SetFieldByName(JNIEnv* env, jboolean* hasException, jobject obj, const char* name, const char* signature,
                        ...) {
    jclass cls;
    jfieldID fid;
    va_list args;

    if (env->EnsureLocalCapacity(3) < 0) goto done2;

    cls = env->GetObjectClass(obj);
    fid = env->GetFieldID(cls, name, signature);
    if (fid == 0) goto done1;

    va_start(args, signature);
    switch (*signature) {
        case '[':
        case 'L':
            env->SetObjectField(obj, fid, va_arg(args, jobject));
            break;
        case 'Z':
            env->SetBooleanField(obj, fid, (jboolean)va_arg(args, int));
            break;
        case 'B':
            env->SetByteField(obj, fid, (jbyte)va_arg(args, int));
            break;
        case 'C':
            env->SetCharField(obj, fid, (jchar)va_arg(args, int));
            break;
        case 'S':
            env->SetShortField(obj, fid, (jshort)va_arg(args, int));
            break;
        case 'I':
            env->SetIntField(obj, fid, va_arg(args, jint));
            break;
        case 'J':
            env->SetLongField(obj, fid, va_arg(args, jlong));
            break;
        case 'F':
            env->SetFloatField(obj, fid, (jfloat)va_arg(args, jdouble));
            break;
        case 'D':
            env->SetDoubleField(obj, fid, va_arg(args, jdouble));
            break;

        default:
            env->FatalError("JWP_SetFieldByName: illegal signature");
    }
    va_end(args);

done1:
    env->DeleteLocalRef(cls);
done2:
    if (hasException) {
        *hasException = env->ExceptionCheck();
    }
}

jvalue JWP_GetStaticFieldByName(JNIEnv* env, jboolean* hasException, const char* classname, const char* name,
                                const char* signature) {
    jclass cls;
    jfieldID fid;
    jvalue result;

    result.i = 0;

    if (env->EnsureLocalCapacity(3) < 0) goto done2;

    cls = env->FindClass(classname);
    if (cls == 0) goto done2;

    fid = env->GetStaticFieldID(cls, name, signature);
    if (fid == 0) goto done1;

    switch (*signature) {
        case '[':
        case 'L':
            result.l = env->GetStaticObjectField(cls, fid);
            break;
        case 'Z':
            result.z = env->GetStaticBooleanField(cls, fid);
            break;
        case 'B':
            result.b = env->GetStaticByteField(cls, fid);
            break;
        case 'C':
            result.c = env->GetStaticCharField(cls, fid);
            break;
        case 'S':
            result.s = env->GetStaticShortField(cls, fid);
            break;
        case 'I':
            result.i = env->GetStaticIntField(cls, fid);
            break;
        case 'J':
            result.j = env->GetStaticLongField(cls, fid);
            break;
        case 'F':
            result.f = env->GetStaticFloatField(cls, fid);
            break;
        case 'D':
            result.d = env->GetStaticDoubleField(cls, fid);
            break;

        default:
            env->FatalError("JWP_GetStaticFieldByName: illegal signature");
    }

done1:
    env->DeleteLocalRef(cls);
done2:
    if (hasException) {
        *hasException = env->ExceptionCheck();
    }
    jboolean jb_check = env->ExceptionCheck();
    if(jb_check){
        env->ExceptionClear();
    }
    if (hasException) {
        *hasException = jb_check;
    }

    return result;
}

void JWP_SetStaticFieldByName(JNIEnv* env, jboolean* hasException, const char* classname, const char* name,
                              const char* signature, ...) {
    jclass cls;
    jfieldID fid;
    va_list args;

    if (env->EnsureLocalCapacity(3) < 0) goto done2;

    cls = env->FindClass(classname);
    if (cls == 0) goto done2;

    fid = env->GetStaticFieldID(cls, name, signature);
    if (fid == 0) goto done1;

    va_start(args, signature);
    switch (*signature) {
        case '[':
        case 'L':
            env->SetStaticObjectField(cls, fid, va_arg(args, jobject));
            break;
        case 'Z':
            env->SetStaticBooleanField(cls, fid, (jboolean)va_arg(args, int));
            break;
        case 'B':
            env->SetStaticByteField(cls, fid, (jbyte)va_arg(args, int));
            break;
        case 'C':
            env->SetStaticCharField(cls, fid, (jchar)va_arg(args, int));
            break;
        case 'S':
            env->SetStaticShortField(cls, fid, (jshort)va_arg(args, int));
            break;
        case 'I':
            env->SetStaticIntField(cls, fid, va_arg(args, jint));
            break;
        case 'J':
            env->SetStaticLongField(cls, fid, va_arg(args, jlong));
            break;
        case 'F':
            env->SetStaticFloatField(cls, fid, (jfloat)va_arg(args, jdouble));
            break;
        case 'D':
            env->SetStaticDoubleField(cls, fid, va_arg(args, jdouble));
            break;

        default:
            env->FatalError("JWP_SetStaticFieldByName: illegal signature");
    }
    va_end(args);

done1:
    env->DeleteLocalRef(cls);
done2:
    if (hasException) {
        *hasException = env->ExceptionCheck();
    }
}
