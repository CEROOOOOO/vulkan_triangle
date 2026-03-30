#pragma once
#include <Windows.h>
#include <iostream>
#include "VulkanFunctions.h"
extern VkExtent3D size; // size of an image
extern VkImage image;            // it stores the handle of created image // creating an image
extern VkImage storage_image;    // it stores the handle of created image // storage image
extern VkImage input_attachment; // it stores the handle of created image // storage image
extern VkCommandBuffer command_buffer;
extern VkImageAspectFlags aspect;
extern VkDeviceSize offset;                       // memory region that should be mapped and packed from cpu its our source which will be from cpu
extern VkDeviceSize data_size;                    // size of data to be packed from cpu to the memory object of gp
bool creatinganimage();
bool allocatingandbinding();
bool settingimagememorybarrier();
bool creatingimageview();
bool stagingresources();