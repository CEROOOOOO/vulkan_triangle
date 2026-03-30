#define VK_USE_PLATFORM_WIN32_KHR
#define VK_NO_PROTOTYPES
#define LoadFunction GetProcAddress
#include <iostream>
#include <Windows.h>
#include "VulkanFunctions.h"
#include <vector>
#include "instance.h"
#include "device.h"
#include "present.h"
#include "buffer.h"
#include "imagebuffer.h"
#include "descriptors.h"
#include "renderpass.h"
#include "cmdbuffer.h"
VkResult result = VK_SUCCESS;
namespace VulkanCookbook
{
#define EXPORTED_VULKAN_FUNCTION(name) PFN_##name name;
#define GLOBAL_LEVEL_VULKAN_FUNCTION(name) PFN_##name name;
#define INSTANCE_LEVEL_VULKAN_FUNCTION(name) PFN_##name name;
#define INSTANCE_LEVEL_VULKAN_FUNCTION_FROM_EXTENSION(name, extension) PFN_##name name;
#define DEVICE_LEVEL_VULKAN_FUNCTION(name) PFN_##name name;
#define DEVICE_LEVEL_VULKAN_FUNCTION_FROM_EXTENSION(name, extension) PFN_##name name;
#include "ListOfVulkanFunctions.inl"
} // namespace VulkanCookbook
int main()
{
    using namespace VulkanCookbook;

    HMODULE vulkan_library = LoadLibrary(L"vulkan-1.dll");
    if (vulkan_library == nullptr)
    {
        std::cout << " your dll is notloaded please fix it asap\n";
        return -1;
    }
    else
    {
        std::cout << " your dll loaded successfully !!!!!!!! letss goooo!!!\n";
    }
    if (!LoadExportedVulkanFunction(vulkan_library))
    {
        std::cout << "error you cant load vulkan functions from macros\n";
    }
    else
    {
        std::cout << ".......................................\n";
    }

    if (!LoadGlobalLevelVulkanFunction())
    {
        std::cout << "error cant load global level vulkan function ";
    }
    else
    {
        std::cout << "yessss !!! ";
    }
    if (!extensioncount())
    {
        std::cout << "error cant get extension count";
    }
    if (!createinstance())
    {
        std::cout << "you fucked up creating instance\n";
    }
    else
    {
        std::cout << "you created a fucking instance letts  gooooooo \n";
    }
    if (!instancelevelfunctions())
    {
        std::cout << "you fooooooool vkinstance should be in global level";
    }
    else
    {
        std::cout << "you loaded instance level functions letsss gooooooo\n";
    }
    if (!instancelevelfunctionsfromextension())
    {
        std::cout << "you didn't loaded ";
    }
    else
    {
        std::cout << "yeah you loaded instance level vylkan function from extension \n";
    }
    if (!enumeratingavailablephysicaldevice(&instance))
    {
        std::cout << "you did something wrong in creating physical devive or using it \n";
    }
    else
    {
        std::cout << "you got physical device  great \n";
    }
    if (!loadinglogicaldevice())
    {
        std::cout << "you couldnt load logical device\n";
    }
    else
    {
        std::cout << "you did loaded logical device\n";
    }
    if (!loadingdevicelevelfunctions())
    {
        std::cout << "cant load device level functions\n";
    }
    else
    {
        std::cout << "loaded device level functions\n";
    }
    if (!loadingdevicelevelfunctionsfromextension())
    {
        std::cout << "you coudnt load device level functions from extensions\n";
    }
    else
    {
        std::cout << "you loaded device level functions from extensions\n";
    }
    if (!gettingqueue())
    {
        std::cout << "cant get the queue\n";
    }
    else
    {
        std::cout << "you got queues for graphics and compute also\n";
    }
    if (!presentingsurface())
    {
        std::cout << "you cant create a presenting surface\n";
    }
    else
    {
        std::cout << "you have a presenting surface hooooraih\n";
    }
    if (!selectingqueuefamilythatsupportspresentationforgivensurface())
    {
        std::cout << "you coudnt create chose a queue for presentation\n";
    }
    else
    {
        std::cout << "yeah succesfully choosed queue family that presentation\n";
    }
    if (!selectingdesiredpresentationmode()) // like fifo , mailbox
    {
        std::cout << "you didnt got what you wanted\n";
    }
    else
    {
        std::cout << "yeah you got your desired presentation mode";
    }
    if (!capabilitiesofpresentationsurface())
    {
        std::cout << "kuch to gadbad hai dayaaa\n";
    }
    else
    {
        std::cout << "you got correct capabilities of you presentation surface\n";
    }
    if (!selectingnumberofswapchainimages())
    {
        std::cout << "coudnt get number of swapchain images";
    }
    else
    {
        std::cout << "you selected how much swapchain images you want";
    }
    if (!choosingsizeofswapchainimages())
    {
        std::cout << "cant choose size of swapchain images\n";
    }
    else
    {
        std::cout << "you correctly choosed your swapchain images\n";
    }
    if (!desiredusageofswapchainimages())
    {
        std::cout << "you couldnt get the desired usage of swapchain images\n";
    }
    else
    {
        std::cout << "you successfully got the desired usage of your swapchain images\n";
    }
    if (!transformationofswapchainimages())
    {
        std::cout << "you didnt succeded in transformation step\n";
    }
    else
    {
        std::cout << "you succeded in transformation of images\n";
    }
    if (!formatofswapchainimages())
    {
        std::cout << "you didnt got format of swapchain image\n";
    }
    else
    {
        std::cout << "you got format of swapchain images\n";
    }
    if (!createswapchain())
    {
        std::cout << "you didnt created swapchain images\n";
    }
    else
    {
        std::cout << "ypu succesfully created swapchain images\n";
    }
    if (!gettinghandlesofswapchain())
    {
        std::cout << " you didnt got handles of swapchain image\n";
    }
    else
    {
        std::cout << "you succesfully got the handles of swapchain image\n";
    }
    if (!creatingsemaphore())
    {
        std::cout << " you couldnt create semaphore \n";
    }
    else
    {
        std::cout << " you created semaphore " << semaphore << "\n";
    }
    if (!creatingfence())
    {
        std::cout << " you couldnt create fence\n";
    }
    else
    {
        std::cout << " you created fence " << "\n";
    }
    if (!acquiringswapchainimages())
    {
        std::cout << " you couldnt acquire swapchain image or can say synchroniszation phase is not corrrect\n";
    }
    else
    {
        std::cout << " you acquired swapchain images\n";
    }
    if (!presentinganimage())
    {
        std::cout << " you couldnt present an image" << " \n";
    }
    else
    {
        std::cout << " you presented images\n";
    }
    if (!creatingbuffer())
    {
        std::cout << " you couldnt present an image" << " \n";
    }
    else
    {
        std::cout << " you presented images\n";
    }
    if (!allocatingandbindingmemory())
    {
        std::cout << " you couldnt present an image" << " \n";
    }
    else
    {
        std::cout << " you presented images\n";
    }
    if (!creatingbufferview())
    {
        std::cout << " you couldnt present an image" << " \n";
    }
    else
    {
        std::cout << " you presented images\n";
    }
    if (!creatinganimage())
    {
        std::cout << " you couldnt present an image" << " \n";
    }
    else
    {
        std::cout << " you presented images\n";
    }
    if (allocatingandbinding())
    {
        std::cout << " you couldnt present an image" << " \n";
    }
    else
    {
        std::cout << " you presented images\n";
    }
    if (!settingimagememorybarrier())
    {
        std::cout << " you couldnt present an image" << " \n";
    }
    else
    {
        std::cout << " you presented images\n";
    }
    if (!creatingimageview())
    {
        std::cout << " you couldnt present an image" << " \n";
    }
    else
    {
        std::cout << " you presented images\n";
    }
    if (!stagingresources())
    {
        std::cout << " you couldnt present an image" << " \n";
    }
    else
    {
        std::cout << " you presented images\n";
    }
    if (!creatingsampler())
    {
        std::cout << " you couldnt present an image" << " \n";
    }
    else
    {
        std::cout << " you presented images\n";
    }
    if (!creatingsampledimage())
    {
        std::cout << " you couldnt present an image" << " \n";
    }
    else
    {
        std::cout << " you presented images\n";
    }
    if (!descriptorsetlayout())
    {
        std::cout << " you couldnt present an image" << " \n";
    }
    else
    {
        std::cout << " you presented images\n";
    }
    if (!descriptorpool())
    {
        std::cout << " you couldnt present an image" << " \n";
    }
    else
    {
        std::cout << " you presented images\n";
    }
    if (!updatingdescriptorsets())
    {
        std::cout << " you couldnt present an image" << " \n";
    }
    else
    {
        std::cout << " you presented images\n";
    }
    if (!renderpassandframebuffer())
    {
        std::cout << " you couldnt present an image" << " \n";
    }
    else
    {
        std::cout << " you presented images\n";
    }
    if (!creatingcommand())
    {
        std::cout << " you couldnt present an image" << " \n";
    }
    else
    {
        std::cout << " you presented images\n";
    }
    if (!creatingsemaphore())
    {
        std::cout << " you couldnt present an image" << " \n";
    }
    else
    {
        std::cout << " you presented images\n";
    }
    if (!creatingfence())
    {
        std::cout << " you couldnt present an image" << " \n";
    }
    else
    {
        std::cout << " you presented images\n";
    }
    if (!submitting())
    {
        std::cout << " you couldnt present an image" << " \n";
    }
    else
    {
        std::cout << " you presented images\n";
    }
    
    return 0;
}
