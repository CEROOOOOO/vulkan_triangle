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
#include "pipeline.h"
#include <GLFW/glfw3.h>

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
    ///////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
    if (LoadExportedVulkanFunction(vulkan_library))std::cout << "fuck you 0\n";
    if (LoadGlobalLevelVulkanFunction())std::cout << "fuck you 1\n";
    if (checkvalidationlayersupport())std::cout << "fuckyou -1\n";
    if (extensioncount())std::cout << "fuck you2\n";
    if (createinstance())std::cout << "fuck you3\n";
    if (instancelevelfunctions())std::cout << "fuck you4\n";
    if (instancelevelfunctionsfromextension())std::cout << "fuck you5\n";
    //               device                      //
    ////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
    if (enumeratingavailablephysicaldevice())std::cout << "fuck you6\n";
    if (loadinglogicaldevice())std::cout << "fuck you7\n";
    if (loadingdevicelevelfunctions())std::cout << "fuck you8\n";
    if (loadingdevicelevelfunctionsfromextension())std::cout << "fuck you9\n";
    if (gettingqueue())std::cout << "fuck you10\n";
    //                presentation                 //
    if (presentingsurface())std::cout << "fuck you11\n";
    if (selectingqueuefamilythatsupportspresentationforgivensurface())std::cout << "fuck you12\n";
    if (selectingdesiredpresentationmode())std::cout << "fuck you13\n";
    if (capabilitiesofpresentationsurface())std::cout << "fuck you14\n";
    if (selectingnumberofswapchainimages())std::cout << "fuck you14\n";
    if (choosingsizeofswapchainimages())std::cout << "fuck you15\n";
    if (desiredusageofswapchainimages())std::cout << "fuck you16\n";
    if (transformationofswapchainimages())std::cout << "fuck you17\n";
    if (createswapchain())std::cout << "fuck you18\n";
    if (gettinghandlesofswapchain())std::cout << "fuck you19\n";
    if (creatingswapchainimageviews()) std::cout << "fuckyounew\n";    ////////////////////////////
    if (creatingsemaphoreimg())std::cout << "fuck you20\n";
    if (creatingfenceimg())std::cout << "fuck you21\n";
    if (creatingcmdforstaging())std::cout << "hiyiyutgutgugu\n";
    if (creatingbuffer())std::cout << "fuck you24\n";
    if (allocatingandbindingmemory())std::cout << "fuck you25\n";
    if (stagingresources())std::cout << "gugujhy\n";
    if (copyingvertexbuffer())std::cout << "iuhikjho9\n";
    if (bufferbinding())std::cout << "iuhikjhozn";
    if (renderpassandframebuffer())std::cout << "fuck you37\n";
    if (creatingcommand())std::cout << "fuck you38\n";
    if (creatingshadermodule())std::cout << "fuck you39\n";
    if (specifyingpipelineshaderstages())std::cout << "fuck you40\n";
    if (vertexbinding())std::cout << "fuck you41\n";
    if (pipelineinputassemblystate())std::cout << "fuck you42\n";
    if (pipelineviewport())std::cout << "fuck you43\n";
    if (specifyingpipelinerasterization())std::cout << "fuck you43\n";
    if (pipelinemultisamplestate())std::cout << "fuck you44\n";
    if (pipelineblendstate())std::cout << "fuck you45\n";
    if (creatingpipeline())std::cout << "fuck you46\n";
    while (!glfwWindowShouldClose(window)) {
        glfwPollEvents();
        acquiringswapchainimages();
        renderloop();
        presentinganimage();
    }
    //  if(creatingbufferview())std::cout<<"fuck you26\n";
      //JUST FORGET ABOUT IMAGE BUFFER LIKE I AM NIT RENDERING ANY TEXTURE YET SO WILL JUST USE BUFFER THATS IT
      //    //if(creatinganimage())std::cout<<"fuck you27\n";
      //if(allocatingandbinding())std::cout<<"fuck you28\n";
      //if(settingimagememorybarrier())std::cout<<"fuck you29\n";
      //if(creatingimageview())std::cout<<"fuck you30\n";
      //if(stagingresources())std::cout<<"fuck you31\n";
      //if(creatingsampler())std::cout<< "fuck you32\n";
      //if (creatingsampledimage())std::cout << "fuck you33\n";
      //if(descriptorsetlayout())std::cout<<"fuck you34\n";
      //if(descriptorpool())std::cout<<"fuck you35\n";
      //if(updatingdescriptorsets())std::cout<<"fuck you36\n";
      ///these two are supposed to be in loop 
}