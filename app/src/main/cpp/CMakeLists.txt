# For more information about using CMake with Android Studio, read the
# documentation: https://d.android.com/studio/projects/add-native-code.html

# Sets the minimum version of CMake required to build the native library.

cmake_minimum_required(VERSION 3.4.1)

# Creates and names a library, sets it as either STATIC
# or SHARED, and provides the relative paths to its source code.
# You can define multiple libraries, and CMake builds them for you.
# Gradle automatically packages shared libraries with your APK.

include_directories(lua)

include_directories(utils)

# 表示把src/main/cpp加入include目录，这样在代码中，使用：#include <...>就能访问到头文件
include_directories(${CMAKE_CURRENT_SOURCE_DIR})

# 添加两个预编译库
add_library(openssl-crypto
        STATIC
        IMPORTED)

set_target_properties(openssl-crypto
        PROPERTIES IMPORTED_LOCATION
        ${CMAKE_CURRENT_SOURCE_DIR}/libs/${ANDROID_ABI}/libcrypto.a)

add_library(openssl-ssl
        STATIC
        IMPORTED)

set_target_properties(openssl-ssl
        PROPERTIES IMPORTED_LOCATION
        ${CMAKE_CURRENT_SOURCE_DIR}/libs/${ANDROID_ABI}/libssl.a)

add_library(curl
        STATIC
        IMPORTED)

set_target_properties(curl
        PROPERTIES IMPORTED_LOCATION
        ${CMAKE_CURRENT_SOURCE_DIR}/libs/${ANDROID_ABI}/libcurl.a)


#不加lstdc++会报错
#DEBUG
set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -std=c++11 -lstdc++ -Wall")
#RELEASE
#set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -std=c++11 -lstdc++ -O2 -Wall -fvisibility=hidden -mllvm -byteguard-cfg=${CMAKE_SOURCE_DIR}/guard.json -Xlinker -Map=${CMAKE_SOURCE_DIR}/libtouchbot.map")


aux_source_directory(lua LUA_SRC)

#list(REMOVE_ITEM LUA_SRC "lua/lua.c")
#list(REMOVE_ITEM LUA_SRC "lua/luac.c")

add_library(lua STATIC ${LUA_SRC})

add_library( # Sets the name of the library.
        touchbot

        # Sets the library as a shared library.
        SHARED



        # Provides a relative path to your source file(s).
        touchbot.cc
        getevent.cc
        ipc.cc
        control.cc
        device.cc
        savebmp.c
        readbmp.c
        rgb_convert.c
        myfb.c
        screen.cc
        android_impl.cc
        crypto_impl.cc
        touch_input.cc
        static_tool.cc
        tbs_loader.cc
        lodepng/lodepng.cpp
        cutils/socket_local_client.c
        cutils/socket_local_server.c
        utils/utils.cc
        utils/jni_wrapper.cc
        utils/logging.cc
        crypto/aes_core.c
        crypto/aes_misc.c
        crypto/zzaes.c
        crypto/rc4.cc
        crypto/base64.c
        )

# Searches for a specified prebuilt library and stores the path as a
# variable. Because CMake includes system libraries in the search path by
# default, you only need to specify the name of the public NDK library
# you want to add. CMake verifies that the library exists before
# completing its build.

#target_compile_options(touchbot PUBLIC -fsanitize=address -fno-omit-frame-pointer -fsanitize-address-use-after-scope)
#set_target_properties(touchbot PROPERTIES LINK_FLAGS -fsanitize=address)

find_library( # Sets the name of the path variable.
        log-lib

        # Specifies the name of the NDK library that
        # you want CMake to locate.
        log)


find_library(
        z-lib
        z )

# Specifies libraries CMake should link to your target library. You
# can link multiple libraries, such as libraries you define in this
# build script, prebuilt third-party libraries, or system libraries.

target_link_libraries( # Specifies the target library.
        touchbot
        lua
        jnigraphics
        # Links the target library to the log library
        # included in the NDK.
        ${log-lib}
        curl
        openssl-ssl
        openssl-crypto
        ${z-lib})