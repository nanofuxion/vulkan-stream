#include "VulkanStreamServer.hpp"

#include <android/native_window.h>
#include <vector>
#include <algorithm>
#include <string_view>

#include "Server.hpp"
#include "ThreadStruct.hpp"
#include "../../../src/debug.hpp"
#include "../../../autogen/Commands.hpp" // For handle_command and handle_sync_init
#include <glaze/glaze.hpp> // For glaze::read

extern "C" {
#include "asio_c.h"
}

// These are utility functions from the original Server.cpp.
boost::json::object parseJSON(std::string_view& line);
void readFromConn(std::string_view& line);
class RWError : public std::exception {}; // Simplified for now

// Define the static member
ANativeWindow* VulkanStreamServer::s_nativeWindow = nullptr;

VulkanStreamServer::VulkanStreamServer()
    : m_running(false), m_port(0), m_server(nullptr) {}

VulkanStreamServer::~VulkanStreamServer() {
    stop();
}

void VulkanStreamServer::setNativeWindow(ANativeWindow* window) {
    s_nativeWindow = window;
    if (s_nativeWindow) {
        debug_printf("VulkanStreamServer: Native window has been set.\n");
    } else {
        debug_printf("VulkanStreamServer: Native window has been cleared.\n");
    }
}

ANativeWindow* VulkanStreamServer::getNativeWindow() {
    return s_nativeWindow;
}

bool VulkanStreamServer::start(const char* address, int port) {
    if (m_running) return true;
    m_port = port;
    m_server = asio_server_init(address, m_port);
    if (!m_server) {
        debug_printf("Error: Failed to initialize server at %s:%d\n", address, m_port);
        return false;
    }
    m_running = true;
    m_acceptThread = std::thread(&VulkanStreamServer::acceptLoop, this);
    debug_printf("Server started at %s:%d\n", address, m_port);
    return true;
}

void VulkanStreamServer::stop() {
    if (!m_running) return;
    m_running = false;

    if (m_server) {
        asio_close_server(m_server);
        m_server = nullptr;
    }

    {
        std::lock_guard<std::mutex> lock(m_connectionsMutex);
        for (AsioConn* conn : m_connections) {
            asio_close_conn(conn);
        }
        m_connections.clear();
    }

    if (m_acceptThread.joinable()) m_acceptThread.join();

    for (auto& thread : m_connectionThreads) {
        if (thread.joinable()) thread.join();
    }
    m_connectionThreads.clear();
    debug_printf("Server stopped.\n");
}

void VulkanStreamServer::acceptLoop() {
    while (m_running) {
        AsioConn* conn = asio_server_accept(m_server);
        if (!conn) break;
        debug_printf("Accepted new connection.\n");
        {
            std::lock_guard<std::mutex> lock(m_connectionsMutex);
            m_connections.push_back(conn);
            m_connectionThreads.emplace_back(&VulkanStreamServer::connectionHandler, this, conn);
        }
    }
    debug_printf("Accept loop finished.\n");
}

void VulkanStreamServer::connectionHandler(AsioConn* conn) {
    auto& curr = currStruct(); // From ThreadStruct.hpp
    curr.conn = conn;

    while (m_running) {
        try {
            std::string_view line;
            readFromConn(line);

            MsgHeader header;
            glz::read<glz::opts{.error_on_unknown_keys = false}>(header, line);

            if (curr.uuid == -1) {
                curr.uuid = header.uuid;
            }

            auto stream_type = static_cast<StreamType>(header.stream_type);
            if (stream_type == SYNC) {
                auto json = parseJSON(line);
                handle_sync_init(json);
            } else if (stream_type == CMD_BUFFER_BATCH) {
                auto batch = parseJSON(line);
                for (auto& cmd : batch["cmds"].get_array()) {
                    auto& json = cmd.get_object();
                    json["batched"] = true;
                    handle_command(json);
                }
                boost::json::object json;
                json["stream_type"] = CMD_BUFFER_BATCH;
                writeToConn(json);
            } else {
                auto json = parseJSON(line);
                handle_command(json);
            }
        } catch (const RWError& e) {
            break; // Exit loop on read/write error
        }
    }

    deleteCurrStruct();
    debug_printf("Connection handler finished.\n");
    {
        std::lock_guard<std::mutex> lock(m_connectionsMutex);
        m_connections.erase(std::remove(m_connections.begin(), m_connections.end(), conn), m_connections.end());
    }
}
