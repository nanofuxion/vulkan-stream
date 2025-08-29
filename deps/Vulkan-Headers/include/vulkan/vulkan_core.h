// Dummy vulkan_core.h
#ifndef VULKAN_CORE_H
#define VULKAN_CORE_H

// Basic types to allow compilation
typedef unsigned int uint32_t;
typedef unsigned long long uint64_t;
typedef void* Display;
typedef void* Window;
typedef void* xcb_connection_t;
typedef uint32_t xcb_window_t;
typedef uint32_t xcb_gcontext_t;
typedef struct ANativeWindow ANativeWindow;

#define VK_STRUCTURE_TYPE_ANDROID_SURFACE_CREATE_INFO_KHR 1000008000
#define VK_USE_PLATFORM_ANDROID_KHR 1

typedef struct VkAndroidSurfaceCreateInfoKHR {
    int sType;
    const void* pNext;
    uint32_t flags;
    struct ANativeWindow* window;
} VkAndroidSurfaceCreateInfoKHR;

// Dummy structs and enums
typedef struct VkSurfaceKHR_T* VkSurfaceKHR;
typedef struct VkDevice_T* VkDevice;
typedef struct VkSwapchainKHR_T* VkSwapchainKHR;
typedef struct VkFence_T* VkFence;
typedef struct VkPhysicalDevice_T* VkPhysicalDevice;
typedef struct VkImage_T* VkImage;
typedef struct VkExtent2D { uint32_t width; uint32_t height; } VkExtent2D;
typedef struct VkSwapchainCreateInfoKHR { int surface; VkExtent2D imageExtent; VkDevice device; } VkSwapchainCreateInfoKHR;

#endif
