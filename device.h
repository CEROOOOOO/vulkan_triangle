#pragma once
#include <Windows.h>
#include <iostream>
#include "VulkanFunctions.h"
bool enumeratingavailablephysicaldevice(VkInstance *pinst);
bool loadingdevicelevelfunctions();
bool loadingdevicelevelfunctionsfromextension();
bool loadinglogicaldevice();
extern VkPhysicalDeviceFeatures device_features;
extern VkPhysicalDeviceProperties device_properties;
extern std::vector<VkQueueFamilyProperties> queue_families;
extern uint32_t compute_queue_family_index;
extern uint32_t graphics_queue_family_index;
extern VkDevice logical_device;
extern  VkPhysicalDevice physical_device;
extern uint32_t queue_index;
extern VkQueue graphics_queue;
extern VkQueue compute_queue;
bool gettingqueue();
bool destroyinglogicaldevice();


