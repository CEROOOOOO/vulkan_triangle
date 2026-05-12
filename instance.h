#pragma once
#include <Windows.h>
#include <iostream>
#include <vector>
bool LoadExportedVulkanFunction(HMODULE vulkan_library);
bool checkvalidationlayersupport();
bool LoadGlobalLevelVulkanFunction();
bool extensioncount();
bool createinstance();
bool instancelevelfunctions();
bool instancelevelfunctionsfromextension();
extern VkInstance instance;
bool destroyingvulkaninstance();
