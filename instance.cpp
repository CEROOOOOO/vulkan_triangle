#define VK_USE_PLATFORM_WIN32_KHR
#define VK_NO_PROTOTYPES//LIKE ITS USED CAUSE WE ARE EXPORTING WITH MACRO OUR SORRY VULKAN'S FUNCTION SO WE ARE SAYING VULKAN TO SHUT UP AND JUST DONT INTERFERE WHEN I AM CALLING VULKAN FUNCTIONS
#define LoadFunction GetProcAddress//i cant get it just think it is required cause i am exprting vulkan funstions not using premadwe
#include <iostream>
#include "VulkanFunctions.h"
#include "instance.h"
#include <vector>
VkInstance instance;//SEE HERE I AM DECLARING INSTANCE WHICH WAS IN EXTERN BEFORE SO NOW THIS INSTANCE HAVE THE DATA ]
//IF I INCLUDED HEADER INSTANCE THEN THE INSTANCE WILL BE DECLARED SO DONT DECLARE NOW IF YOU DECLARED HERE 
const uint32_t WIDTH = 800;
const uint32_t HEIGHT = 600;

const std::vector<const char*> validationLayers = {
    "VK_LAYER_KHRONOS_validation"
};

#ifdef NDEBUG
const bool enableValidationLayers = false;
#else
const bool enableValidationLayers = true;
#endif
std::vector<char const*> desired_extensions = {
VK_KHR_SURFACE_EXTENSION_NAME,
#ifdef VK_USE_PLATFORM_WIN32_KHR
    VK_KHR_WIN32_SURFACE_EXTENSION_NAME
#endif
#ifdef VK_USE_PLATFORM_XCB_KHR
        VK_KHR_XCB_SURFACE_EXRTENSION_NAME
#endif
#ifdef VK_USE_PLATFORM_XLIB_KHR
            VK_KHR_XLIB_SURFACE_EXRTENSION_NAME
#endif

};
bool checkvalidationlayersupport() {
    using namespace VulkanCookbook;
    uint32_t layerCount;
    vkEnumerateInstanceLayerProperties(&layerCount, nullptr);

    std::vector<VkLayerProperties> availableLayers(layerCount);
    vkEnumerateInstanceLayerProperties(&layerCount, availableLayers.data());
    for (const char* layerName : validationLayers) {//layers which i want 
        bool layerFound = false;

        for (const auto& layerProperties : availableLayers) {//layers which i have
            if (strcmp(layerName, layerProperties.layerName) == 0) {//compare compare two string and if 0 i get 0 if two are same 
                layerFound = true;
                break;
            }
        }

        if (!layerFound) {
            return false;
        }
    }

    return true;

    return true;
}
bool LoadExportedVulkanFunction(HMODULE vulkan_library)
{
    using namespace VulkanCookbook;

#define EXPORTED_VULKAN_FUNCTION(name)                       \
    name = (PFN_##name)LoadFunction(vulkan_library, #name);  \
    if (name == nullptr)                                     \
    {                                                        \
        std::cout << "nope cant export " #name << std::endl; \
        return false;                                        \
    }
#include "ListOfVulkanFunctions.inl"
#undef EXPORTED_VULKAN_FUNCTION
    return true;
}
bool LoadGlobalLevelVulkanFunction()
{
    using namespace VulkanCookbook;
#define GLOBAL_LEVEL_VULKAN_FUNCTION(name)                                        \
    name = (PFN_##name)vkGetInstanceProcAddr(nullptr, #name);                     \
    if (name == nullptr)                                                          \
    {                                                                             \
        std::cout << "nope cant load global vulkan function " #name << std::endl; \
        return false;                                                             \
    }
#include "ListOfVulkanFunctions.inl"
#undef GLOBAL_LEVEL_VULKAN_FUNCTION
    return true;
}
bool extensioncount()
{
    using namespace VulkanCookbook;
    uint32_t extensions_count = 0;
    VkResult result = VK_SUCCESS;
    result = vkEnumerateInstanceExtensionProperties(nullptr, &extensions_count, nullptr);//like these are for instance level extensiins
    if ((result != VK_SUCCESS) || (extensions_count == 0))
    {
        std::cout << "Could get number of instance" << std::endl;
        return false;
    }
    std::vector<VkExtensionProperties> available_extensions;
    available_extensions.resize(extensions_count);
    result = vkEnumerateInstanceExtensionProperties(nullptr, &extensions_count, &available_extensions[0]);
    if ((result != VK_SUCCESS) || (extensions_count == 0))
    {
        std::cout << "Could get number of instance" << std::endl;
        return false;
    }
    std::cout << "extension count " << extensions_count << "\n";

    return true;
}
bool createinstance()
{
    using namespace VulkanCookbook;
    const char* application_name = "VUUUIULKANN";
    VkApplicationInfo application_info = {
        VK_STRUCTURE_TYPE_APPLICATION_INFO,
        nullptr,
        application_name,
        VK_MAKE_VERSION(1, 0, 0),
        "vulkan cookbook",
        VK_MAKE_VERSION(1, 0, 0),
        VK_MAKE_VERSION(1, 0, 0) };
    VkInstanceCreateInfo instance_create_info = {
        VK_STRUCTURE_TYPE_INSTANCE_CREATE_INFO,
        nullptr,
        0,
        &application_info,
        static_cast<uint32_t>(validationLayers.size()),
        validationLayers.size() > 0 ? &validationLayers[0] : nullptr,
        static_cast<uint32_t>(desired_extensions.size()),
        desired_extensions.size() > 0 ? &desired_extensions[0] : nullptr };
    if (enableValidationLayers && !checkvalidationlayersupport()) {
        throw std::runtime_error("validation layers requested, but not available!");
    }
    VkResult result = vkCreateInstance(&instance_create_info, nullptr, &instance);//this function is from vullkan dll so its loading
    if ((result != VK_SUCCESS) || (instance == VK_NULL_HANDLE))
    {
        std::cout << "not created instance " << std::endl;
    }
    std::cout << "Available Vulkan extensions:\n";
    for (auto& ext : desired_extensions)
    {
        std::cout << "  " << ext << std::endl;
    }

    return true;
}
bool instancelevelfunctions()
{
    using namespace VulkanCookbook;
#define INSTANCE_LEVEL_VULKAN_FUNCTION(name)                                                      \
    name = (PFN_##name)vkGetInstanceProcAddr(instance, #name);                                    \
    if (name == nullptr)                                                                          \
    {                                                                                             \
        std ::cout << "couldn't load instance level vulkan function named :" #name << std ::endl; \
        return false;                                                                             \
    }
#include "ListOfVulkanFunctions.inl"
#undef INSTANCE_LEVEL_VULKAN_FUNCTION
    return true;
}
bool instancelevelfunctionsfromextension()
{
    using namespace VulkanCookbook;
#define INSTANCE_LEVEL_VULKAN_FUNCTION_FROM_EXTENSION(name, extension)                       \
    for (auto &enabled_extension : desired_extensions)                                       \
    {                                                                                        \
        if (std::string(enabled_extension) == std::string(extension))                        \
        {                                                                                    \
            name = (PFN_##name)vkGetInstanceProcAddr(instance, #name);                       \
            if (name == nullptr)                                                             \
            {                                                                                \
                std::cout << "couldn't load extension Vulkan function: " #name << std::endl; \
                return false;                                                                \
            }                                                                                \
        }                                                                                    \
    }

#include "ListOfVulkanFunctions.inl"
#undef INSTANCE_LEVEL_VULKAN_FUNCTION_FROM_EXTENSION
    return true;
}

bool destroyingvulkaninstance()
{
    using namespace VulkanCookbook;
    if (instance)
    {
        vkDestroyInstance(instance, nullptr);
        instance = VK_NULL_HANDLE;
    }
    return true;
}


