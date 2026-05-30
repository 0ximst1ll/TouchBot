package com.lxyxlx.touchbot;

import com.google.gson.Gson;
import com.google.gson.reflect.TypeToken;

import java.lang.reflect.Type;
import java.util.List;

import androidx.annotation.NonNull;

public class JsonUtil {
    private static Gson gson;

    static {
        gson = null;
        if (gson == null) {
            gson = new Gson();
        }
    }

    private JsonUtil() {
    }

    public static <T> List<T> jsonList(String str, Class<T> cls) {
        if (gson == null) {
            gson = new Gson();
        }
        return (List) gson.fromJson(str, new TypeToken<List<T>>() {
        }.getType());
    }

    public static <T> T jsonToMsg(String str, Class<T> cls) {
        if (gson == null) {
            gson = new Gson();
        }
        return gson.fromJson(str, cls);
    }

    public static <T> T jsonToMsg(String str, Type type) {
        if (gson == null) {
            gson = new Gson();
        }
        return gson.fromJson(str, type);
    }

    public static String toJson(@NonNull Object obj) {
        if (gson == null) {
            gson = new Gson();
        }
        return gson.toJson(obj);
    }
}
