cmake_minimum_required(VERSION 3.22)
project(tarkam)
add_library(tarkam SHARED
    jni/main.cpp
    ${ANDROID_NDK}/sources/android/native_app_glue/android_native_app_glue.c)
target_include_directories(tarkam PRIVATE
    ${ANDROID_NDK}/sources/android/native_app_glue)
target_link_libraries(tarkam android log EGL GLESv2)
target_link_options(tarkam PRIVATE -u ANativeActivity_onCreate)
