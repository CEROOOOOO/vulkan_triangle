#pragma once
#include <Windows.h>
#include <iostream>
#include "VulkanFunctions.h"
extern VkCommandPool command_pool;
extern std::vector<VkCommandBuffer> command_buffers;
extern VkDeviceSize destination_offset;
extern VkSemaphore semaphorecmd;
extern VkFence fencecmd;
extern VkCommandBuffer command_buffer;
extern VkSemaphore renderfinishedsemaphore;
bool creatingcommand();
bool renderloop();
bool creatingsemaphore();
bool creatingfence();
bool submitting();
bool destroyingfence();
bool destroyingSemaphore();
bool destroyingcmd();
bool destroyingcmdpool();
