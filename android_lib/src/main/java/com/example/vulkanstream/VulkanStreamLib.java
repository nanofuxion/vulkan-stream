package com.example.vulkanstream;

import android.view.Surface;

public class VulkanStreamLib {

    // Used to load the 'vulkan_stream' library on application startup.
    static {
        System.loadLibrary("vulkan_stream");
    }

    // Native methods that are implemented by the JNI bridge.

    /**
     * Initializes the native server instance.
     * @return A pointer to the native server instance, to be used in other native calls.
     */
    public static native long nativeInit();

    /**
     * Starts the server on the specified address and port.
     * @param serverPtr The pointer to the native server instance.
     * @param address The IP address to listen on.
     * @param port The port number to listen on.
     */
    public static native void nativeStart(long serverPtr, String address, int port);

    /**
     * Stops the server.
     * @param serverPtr The pointer to the native server instance.
     */
    public static native void nativeStop(long serverPtr);

    /**
     * Sets the Android Surface to be used for rendering.
     * @param surface The Surface object from a SurfaceView or SurfaceTexture.
     */
    public static native void nativeSetSurface(Surface surface);

    /**
     * Stops and destroys the native server instance, cleaning up all resources.
     * @param serverPtr The pointer to the native server instance.
     */
    public static native void nativeDestroy(long serverPtr);
}
