#include <jni.h>
#include <android/native_window_jni.h>
#include "VulkanStreamServer.hpp"

// The JNI functions must be named according to the Java package and class structure.
// I'm assuming a package `com.example.vulkanstream` and a class `VulkanStreamLib`.

extern "C" {

JNIEXPORT jlong JNICALL
Java_com_example_vulkanstream_VulkanStreamLib_nativeInit(JNIEnv* env, jclass clazz) {
    // Create a new server instance on the heap and return its address as a long.
    VulkanStreamServer* server = new VulkanStreamServer();
    return reinterpret_cast<jlong>(server);
}

JNIEXPORT void JNICALL
Java_com_example_vulkanstream_VulkanStreamLib_nativeStart(JNIEnv* env, jclass clazz, jlong server_ptr, jstring address, jint port) {
    VulkanStreamServer* server = reinterpret_cast<VulkanStreamServer*>(server_ptr);
    if (server) {
        const char* addressStr = env->GetStringUTFChars(address, nullptr);
        server->start(addressStr, port);
        env->ReleaseStringUTFChars(address, addressStr);
    }
}

JNIEXPORT void JNICALL
Java_com_example_vulkanstream_VulkanStreamLib_nativeStop(JNIEnv* env, jclass clazz, jlong server_ptr) {
    VulkanStreamServer* server = reinterpret_cast<VulkanStreamServer*>(server_ptr);
    if (server) {
        server->stop();
    }
}

JNIEXPORT void JNICALL
Java_com_example_vulkanstream_VulkanStreamLib_nativeSetSurface(JNIEnv* env, jclass clazz, jobject surface) {
    ANativeWindow* window = nullptr;
    if (surface) {
        window = ANativeWindow_fromSurface(env, surface);
    }
    // Set the window handle statically. This will be picked up by the generated
    // vkCreateAndroidSurfaceKHR command handler.
    VulkanStreamServer::setNativeWindow(window);
}

JNIEXPORT void JNICALL
Java_com_example_vulkanstream_VulkanStreamLib_nativeDestroy(JNIEnv* env, jclass clazz, jlong server_ptr) {
    VulkanStreamServer* server = reinterpret_cast<VulkanStreamServer*>(server_ptr);
    if (server) {
        server->stop();
        delete server;
    }
    // Also clear the native window reference on destroy.
    VulkanStreamServer::setNativeWindow(nullptr);
}

} // extern "C"
