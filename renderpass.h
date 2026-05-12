#pragma once
#include <Windows.h>
#include <iostream>
#include "VulkanFunctions.h"
extern VkRenderPass render_pass;
extern VkFramebuffer framebuffer;
bool renderpassandframebuffer();
extern     std::vector<VkFramebuffer>swapchain_frame_buffers;