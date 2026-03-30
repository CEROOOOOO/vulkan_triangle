#pragma once
#include <Windows.h>
#include <iostream>
#include "VulkanFunctions.h"
bool presentingsurface();
extern VkSurfaceKHR presentation_surface;
bool selectingqueuefamilythatsupportspresentationforgivensurface();
extern VkPresentModeKHR present_mode;
extern VkSurfaceCapabilitiesKHR surface_capabilities;
bool selectingdesiredpresentationmode();
bool capabilitiesofpresentationsurface();
bool selectingnumberofswapchainimages();
bool choosingsizeofswapchainimages();
bool desiredusageofswapchainimages();
bool transformationofswapchainimages();
bool formatofswapchainimages();
bool createswapchain();
bool gettinghandlesofswapchain();
bool acquiringswapchainimages();
bool presentinganimage();
extern uint32_t number_of_images;
extern VkExtent2D size_of_images;
extern VkSurfaceTransformFlagBitsKHR surface_transform;
extern VkFormat image_format;
extern VkColorSpaceKHR image_color_space;
extern std::vector<VkSurfaceFormatKHR> surface_formats;
extern VkSwapchainKHR swapchain;
extern VkSemaphore semaphore;
extern VkFence fence;
extern std::vector<VkImage> swapchain_images;
extern uint32_t image_index;
