#pragma once
#include <Windows.h>
#include <iostream>
#include "VulkanFunctions.h"
extern VkExtent3D size; // size of an image
extern VkImage image;            // it stores the handle of created image // creating an image
extern VkImage storage_image;    // it stores the handle of created image // storage image
extern VkImage input_attachment; // it stores the handle of created image // storage image
extern VkImageAspectFlags aspect;
bool creatinganimage();
bool allocatingandbinding();
bool settingimagememorybarrier();
bool creatingimageview();
bool stagingresources();