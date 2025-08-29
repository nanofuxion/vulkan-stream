cmake_minimum_required(VERSION 3.22.1)

project(VulkanStream)

# Add a placeholder for the JNI bridge file, which will be created later.
# This ensures CMake knows about it from the start.
file(WRITE jni_bridge.cpp "")

# Add a placeholder for the VulkanStreamServer class files.
file(WRITE VulkanStreamServer.cpp "")
file(WRITE VulkanStreamServer.hpp "")

# Add compile definitions for Android Vulkan support.
# This is equivalent to the -DVK_USE_PLATFORM_ANDROID_KHR flag.
add_compile_definitions(VK_USE_PLATPLATFORM_ANDROID_KHR)

# The original build system uses a CLIENT definition to distinguish
# between client and server builds. For this Android library (the server),
# we ensure CLIENT is not defined.

# Set the path to the project root to simplify other paths.
set(PROJECT_ROOT_PATH "${CMAKE_CURRENT_SOURCE_DIR}/../../../")

# Add include directories.
# These paths are relative to this CMakeLists.txt file.
include_directories(
    ${PROJECT_ROOT_PATH}/src
    ${PROJECT_ROOT_PATH}/optimization
    ${PROJECT_ROOT_PATH}/autogen

    # The following are external dependencies. We assume they are placed in a 'deps' folder.
    # The user will need to provide these dependencies.
    ${PROJECT_ROOT_PATH}/deps/Vulkan-Headers/include
    ${PROJECT_ROOT_PATH}/deps/boost
    ${PROJECT_ROOT_PATH}/deps/asio_c
    ${PROJECT_ROOT_PATH}/deps/glaze/include
    ${PROJECT_ROOT_PATH}/deps/simdutf/singleheader
    ${PROJECT_ROOT_PATH}/deps/xxHash-3
    ${PROJECT_ROOT_PATH}/deps/shm_open_anon
)

# Gather all the source files.
file(GLOB_RECURSE NATIVE_SOURCES
    "${PROJECT_ROOT_PATH}/src/*.cpp"
    "${PROJECT_ROOT_PATH}/optimization/*.cpp"
    "${PROJECT_ROOT_PATH}/autogen/*.cpp"
    "${PROJECT_ROOT_PATH}/deps/shm_open_anon/shm_open_anon.c" # Assumed location
)

# Add the main native library.
# This library will be compiled into libvulkan_stream.so.
add_library(
    vulkan_stream
    SHARED
    ${NATIVE_SOURCES}
    jni_bridge.cpp
    VulkanStreamServer.cpp
)

# Find and link against the Android NDK's Vulkan and log libraries.
find_library(VULKAN_LIBRARY vulkan)
find_library(LOG_LIBRARY log)

target_link_libraries(
    vulkan_stream
    ${VULKAN_LIBRARY}
    ${LOG_LIBRARY}
)

# Instructions for handling dependencies:
#
# asio_c:
# The original project uses a pre-built or separately built asio_c library.
# If asio_c is provided as a CMake project, you can add it like this:
# add_subdirectory(${PROJECT_ROOT_PATH}/deps/asio_c out/asio_c)
# target_link_libraries(vulkan_stream asio_c)
#
# xxHash:
# The original project links against libxxhash.a.
# If xxHash is provided as a CMake project, you can add it like this:
# add_subdirectory(${PROJECT_ROOT_PATH}/deps/xxHash-3 out/xxHash-3)
# target_link_libraries(vulkan_stream xxhash)
#
# If pre-built static libraries are provided, you can link them directly:
# target_link_libraries(vulkan_stream ${PROJECT_ROOT_PATH}/deps/asio_c/libasio_c.a)
# target_link_libraries(vulkan_stream ${PROJECT_ROOT_PATH}/deps/xxHash-3/libxxhash.a)
