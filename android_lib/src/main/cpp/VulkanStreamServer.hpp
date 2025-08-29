#ifndef VULKAN_STREAM_SERVER_HPP
#define VULKAN_STREAM_SERVER_HPP

#include <thread>
#include <vector>
#include <atomic>
#include <mutex>

// Forward declare Android-specific types
struct ANativeWindow;

// Forward declare types from the asio_c library
struct AsioServer;
struct AsioConn;

class VulkanStreamServer {
public:
    VulkanStreamServer();
    ~VulkanStreamServer();

    // Starts the server, which will begin listening for client connections on the specified address and port.
    bool start(const char* address, int port);

    // Stops the server, closes all connections, and cleans up resources.
    void stop();

    // This function must be called from the JNI layer to provide the ANativeWindow.
    static void setNativeWindow(ANativeWindow* window);
    static ANativeWindow* getNativeWindow();

private:
    // The main loop that accepts new client connections.
    void acceptLoop();

    // Handles communication with a single connected client.
    void connectionHandler(AsioConn* conn);

    std::atomic<bool> m_running;
    int m_port;
    AsioServer* m_server;
    std::thread m_acceptThread;

    std::vector<std::thread> m_connectionThreads;
    std::vector<AsioConn*> m_connections;
    std::mutex m_connectionsMutex;

    // Static pointer to the ANativeWindow provided by the Android app.
    static ANativeWindow* s_nativeWindow;
};

#endif // VULKAN_STREAM_SERVER_HPP
