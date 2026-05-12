#define VK_NO_PROTOTYPES
#include <iostream>
#include <vector>
#include <string>
#include "device.h"
#include "instance.h"
#include "present.h"
VkPhysicalDeviceFeatures device_features;//NEVER FORGET TO REDECLARE IN CPP WHICH WILL USE EXTERN 
VkPhysicalDeviceProperties device_properties;//THAT EXTERN JUST SAID THAT ITS PRESENT BUT NEVER DECLARED
std::vector<VkQueueFamilyProperties> queue_families;//YOU HAVE TO DECLARE EVERYTHING HERE IF YOU ARE USING IT HERE 
uint32_t compute_queue_family_index;//IF YOU WANT TO USE THAT EXTERN SOMEWHERE ELSE THEN DECLARE THAT STRCUT OR VARIABLE THERE
uint32_t graphics_queue_family_index;//IF DIDNT YOU GET SOME LKNK 2001
VkDevice logical_device;
uint32_t queue_index = 0;
VkQueue graphics_queue;
VkQueue compute_queue;
VkPhysicalDevice physical_device;

std::vector<char const*> device_extensions = {
    VK_KHR_SWAPCHAIN_EXTENSION_NAME

};
VkResult resultd = VK_SUCCESS;
bool enumeratingavailablephysicaldevice()
{
    using namespace VulkanCookbook;
    uint32_t devices_count = 0;
    resultd = vkEnumeratePhysicalDevices(instance, &devices_count, nullptr);///i am storing in devuce count btw
    if ((resultd != VK_SUCCESS) || (devices_count == 0))
    {
        std::cout << "couldnt get number of physical devices" << std::endl;
        std::cout << "device count " << devices_count << "\n";
        return false;
    }
    std::cout << "device count " << devices_count << "\n";
    std::vector<VkPhysicalDevice> available_devices;
    available_devices.resize(devices_count);
    resultd = vkEnumeratePhysicalDevices(instance, &devices_count, &available_devices[0]);
    if ((resultd != VK_SUCCESS) || (devices_count == 0))
    {
        std::cout << "couldnt enumerate physical device";
        return false;
    }
    std::cout << "physical device created\n";
    physical_device = available_devices[1];///////////////////nvidia aaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaa//HERE I AM ASSIGNINNG MY PHYSICAL DEVICE PHYSICAL DEVICE IS CREATED 
    std::cout << "physical_device is " << physical_device << "\n";
    uint32_t extension_count = 0;
    resultd = vkEnumerateDeviceExtensionProperties(physical_device, nullptr, &extension_count, nullptr);//CHECKING THE EXTENSIONS IT WILL PROVID E
    if ((resultd != VK_SUCCESS) || (extension_count == 0))
    {
        std::cout << "couldnt get extension count";
        return false;
    }
    else
    {
        std::cout << "extension count " << extension_count << "\n";
    }
    std::vector<VkExtensionProperties> available_extensions;
    available_extensions.resize(extension_count);
    resultd = vkEnumerateDeviceExtensionProperties(physical_device, nullptr, &extension_count, &available_extensions[0]);
    if ((resultd != VK_SUCCESS) || (extension_count == 0))
    {
        std::cout << "couldnt enumerate device extensions" << std::endl;
        return false;
    }
    vkGetPhysicalDeviceFeatures(physical_device, &device_features);//LIKE FEATURES AND PROPERTIES
    vkGetPhysicalDeviceProperties(physical_device, &device_properties);
    std::cout << "your device is " << device_properties.deviceName << "\n";//NVIDIAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA
    std::cout << "your driver version is " << device_properties.driverVersion << "\n";
    if (!device_features.geometryShader)
    {
        std::cout << "geometry shader is not supported you fool" << std::endl;
    }
    else
    {
        device_features = {};
        device_features.geometryShader = VK_TRUE;
        std::cout << "geometry shader is suppported \n";
    }
    uint32_t queue_families_count = 0;//SEE THERE ARE GRAPHICS QUEUE COMPUTE QUEUE IT IS JUST GROUP OF QUEUE
    vkGetPhysicalDeviceQueueFamilyProperties(physical_device, &queue_families_count, nullptr);//FOR CREATING ANYTHING WE ARE SUPPOSED TO FORM A QUEUE THERE ARE GRAPHICS QUEUE COMPUTE QUEUE
    if (queue_families_count == 0)
    {
        std::cout << "error getting queue count " << std::endl;
        return false;
    }
    else
    {
        std::cout << "queue families count " << queue_families_count << std::endl;
    }
    queue_families.resize(queue_families_count);
    vkGetPhysicalDeviceQueueFamilyProperties(physical_device, &queue_families_count, &queue_families[0]);
    if (queue_families_count == 0)
    {
        std::cout << "cant get the queue families itself";
        return false;
    }
    VkQueueFlags desired_capabilities_for_graphics = VK_QUEUE_GRAPHICS_BIT;
    for (uint32_t INDEX = 0; INDEX < static_cast<uint32_t>(queue_families.size()); INDEX++)
    {
        if ((queue_families[INDEX].queueCount > 0) && (queue_families[INDEX].queueFlags & desired_capabilities_for_graphics))//HERE ITS TO CHECK IF OUR QUEUE FAMILY SUPPORTS GRAPHICS OR NOT 
        {//LISTEN THERE MAY BE MANY FLAGS A QUEUE FAMILY CAN SUPPORT SO THAT & IS CHECKING WHETHER ITS SUPPORTED OR NOT
            graphics_queue_family_index = INDEX;//OK SO IT WILL STORE WHICH QUEUE FAMILY SUPPORTS GHRAPHICS
            std::cout << "graphics queue family index is " << graphics_queue_family_index <<"\n";
            break;//after finding just break
        }
    }
    VkQueueFlags desired_capabilities_for_compute = VK_QUEUE_COMPUTE_BIT;
    for (uint32_t INDEX = 0; INDEX < static_cast<uint32_t>(queue_families.size()); INDEX++)
    {
        if ((queue_families[INDEX].queueCount > 0) && (queue_families[INDEX].queueFlags & desired_capabilities_for_compute))
        {
            compute_queue_family_index = INDEX;//after finding which queue family supports just break;
            std::cout << "compute queue family index is " << compute_queue_family_index << "\n";
            break;
        }
    }
    return true;
}
bool loadingdevicelevelfunctions()
{//LOADING DEVICE LEVEL FUNCTIONS
    using namespace VulkanCookbook;
#define DEVICE_LEVEL_VULKAN_FUNCTION(name)                                                      \
    name = (PFN_##name)vkGetDeviceProcAddr(logical_device, #name);                              \
    if (name == nullptr)                                                                        \
    {                                                                                           \
        std ::cout << "couldn't load device level vulkan functions named: " #name << std ::endl; \
        return false;                                                                           \
    }
#include "ListOfVulkanFunctions.inl"
#undef DEVICE_LEVEL_VULKAN_FUNCTION
    return true;
}
bool loadingdevicelevelfunctionsfromextension()
{
    using namespace VulkanCookbook;
#define DEVICE_LEVEL_VULKAN_FUNCTION_FROM_EXTENSION(name, extension)                                            \
    for (auto &enabled_extension : device_extensions)                                                           \
    {                                                                                                           \
        if (std::string(enabled_extension) == std::string(extension))                                           \
        {                                                                                                       \
            name = (PFN_##name)vkGetDeviceProcAddr(logical_device, #name);                                      \
            if (name == nullptr)                                                                                \
            {                                                                                                   \
                std::cout << "Couldn't load Vulkan device function from extension named: " #name << std ::endl; \
                return false;                                                                                   \
            }                                                                                                   \
        }                                                                                                       \
    }
#include "ListOfVulkanFunctions.inl"
#undef DEVICE_LEVEL_VULKAN_FUNCTION_FROM_EXTENSION
    return true;
}
bool loadinglogicaldevice()
{
    using namespace VulkanCookbook;
    struct QueueInfo//for logical device we have to specify which queue to use 
    {
        uint32_t FamilyIndex;
        std::vector<float> Priorities;
    };
    std::vector<VkDeviceQueueCreateInfo> queue_create_infos;
    std::vector<QueueInfo> requested_queues = { {graphics_queue_family_index, {1.0f}} };//graphics is my priority 
    if (graphics_queue_family_index != compute_queue_family_index)
    {
        requested_queues.push_back({ compute_queue_family_index, {1.0f} });
    }
    for (auto& info : requested_queues)//with this info has every val
    {
        queue_create_infos.push_back({ VK_STRUCTURE_TYPE_DEVICE_QUEUE_CREATE_INFO,
                                      nullptr,
                                      0,
                                      info.FamilyIndex,//though it will have graphics
                                      static_cast<uint32_t>(info.Priorities.size()),
                                      info.Priorities.size() > 0 ? &info.Priorities[0] : nullptr });
    };
    VkDeviceCreateInfo device_create_info = {
        VK_STRUCTURE_TYPE_DEVICE_CREATE_INFO,
        nullptr,
        0,
        static_cast<uint32_t>(queue_create_infos.size()),
        queue_create_infos.size() > 0 ? &queue_create_infos[0] : nullptr,
        0,
        nullptr,
        static_cast<uint32_t>(device_extensions.size()),
        device_extensions.size() > 0 ? &device_extensions[0] : nullptr,
        &device_features

    };
    resultd = vkCreateDevice(physical_device, &device_create_info, nullptr, &logical_device);
    if ((resultd != VK_SUCCESS) || (logical_device == VK_NULL_HANDLE))
    {
        std::cout << "could not create logical device " << std::endl;
        return false;
    }
    std::cout << "created logical device\n";
    std::cout << "your logical device is" << logical_device << "\n";
    return true;
}
bool gettingqueue()
{
    using namespace VulkanCookbook;
    vkGetDeviceQueue(logical_device, graphics_queue_family_index, queue_index, &graphics_queue);//so here i am getting graphics queue cause i am entering index of queue family which supported graophics
    vkGetDeviceQueue(logical_device, compute_queue_family_index, queue_index, &compute_queue);
    std::cout << "your graphics queue is " << graphics_queue << "\n";
    std::cout << "your compute queue is " << compute_queue << "\n";
    return true;
}
bool destroyinglogicaldevice()
{
    using namespace VulkanCookbook;
    if (logical_device)
    {
        vkDestroyDevice(logical_device, nullptr);
        logical_device = VK_NULL_HANDLE;
    }
    return true;
}