#define VK_USE_PLATFORM_WIN32_KHR
#define VK_NO_PROTOTYPES
#include <iostream>
#include <vector>
#include <string>
#include "present.h"
#include "instance.h"
#include "device.h"
#include "buffer.h"
#include "cmdbuffer.h"
#include <GLFW/glfw3.h>
VkResult resultp = VK_SUCCESS;
VkResult resultp1 = VK_SUCCESS;
VkSurfaceKHR presentation_surface = VK_NULL_HANDLE;
VkPresentModeKHR present_mode;
VkSurfaceCapabilitiesKHR surface_capabilities;
uint32_t number_of_images;
VkExtent2D size_of_images;
VkSurfaceTransformFlagBitsKHR surface_transform;
VkFormat image_format = VK_FORMAT_R8G8B8A8_UNORM;
VkColorSpaceKHR image_color_space = VK_COLOR_SPACE_SRGB_NONLINEAR_KHR;
std::vector<VkSurfaceFormatKHR> surface_formats;
VkSwapchainKHR swapchain;
VkSemaphore imageavailablesemaphore;//signaled in vkacquirenext
VkFence inflightfence;//so this waits indefinetly full untill the queue submission
VkQueue present_queue;
uint32_t present_queue_index;
std::vector<VkImage> swapchain_images;
uint32_t image_index;
std::vector<VkImageView> swapchain_image_views;
GLFWwindow* window;

LRESULT CALLBACK WindowProc(HWND hWnd, UINT uMsg, WPARAM wParam, LPARAM lParam)//see this block handles our input kindaa 
{
    switch (uMsg)//see dont stres over it its like taking our inputs from keyboard and we are defining what we are supposed to do
    {
    case WM_DESTROY:
        PostQuitMessage(0);
        return 0;
    case  WM_KEYDOWN:
        if (wParam == 'Z')
        {
            MessageBox(hWnd, L"please please vulkan i beg you please behave properly you are ruining my mental health", L"YOUUU FUCKING FOOOOOOL", MB_OK);
        }
        break;

        // Handle other messages here (WM_PAINT, WM_COMMAND, etc.)

    default:
        return DefWindowProc(hWnd, uMsg, wParam, lParam);//idk this also but its required
    }
}
bool presentingsurface()
{//nothing i a just creating window surface
    if (!glfwInit()) {
        return -1;
    }
    glfwWindowHint(GLFW_CLIENT_API, GLFW_NO_API);
    window = glfwCreateWindow(640, 480, "Vulkan Window", NULL, NULL);
    if (!window) {
        glfwTerminate();
        return -1;
    }

    resultp = glfwCreateWindowSurface(instance, window, NULL, &presentation_surface);

    if ((VK_SUCCESS != resultp) || (VK_NULL_HANDLE == presentation_surface))
    {
        std::cout << "Couldnt create presentation surface." << std::endl;
        return false;
    }
    return true;
}
bool selectingqueuefamilythatsupportspresentationforgivensurface()
{
    using namespace VulkanCookbook;

    uint32_t present_queue_family_index = 0;
    for (uint32_t INDEX = 0; INDEX < static_cast<uint32_t>(queue_families.size()); INDEX++)
    {
        VkBool32 presentation_supported = VK_FALSE;
         resultp = vkGetPhysicalDeviceSurfaceSupportKHR(physical_device, INDEX, presentation_surface, &presentation_supported);
        if ((VK_SUCCESS == resultp) && (VK_TRUE == presentation_supported))
        {
            present_queue_family_index = INDEX;
            std::cout << "queue family index " << present_queue_family_index << "\n";//same like graphics and compute queue
            break;//just getting one queue cause why to go check if i only want one
        }
    }
    vkGetDeviceQueue(logical_device, present_queue_family_index, queue_index, &present_queue);
    return true;
}
bool selectingdesiredpresentationmode()
{
    using namespace VulkanCookbook;
    VkPresentModeKHR desired_present_mode = VK_PRESENT_MODE_MAILBOX_KHR;//so its like my desired presentation mode of swapchain
    uint32_t present_modes_count = 0;
    resultp = vkGetPhysicalDeviceSurfacePresentModesKHR(physical_device, presentation_surface, &present_modes_count, nullptr);//getting modes count first 
    if ((resultp != VK_SUCCESS) || present_modes_count == 0)
    {
        std::cout << " cant get present modes \n";
        return false;
    }
    else
    {
        std::cout << "your present modes count is" << " " << present_modes_count << "\n";
        std::cout << "your presentation surface " << presentation_surface << "\n";
        std::cout << "your present queue is " << present_queue << "\n";
        std::cout << "physical device valid " << physical_device << "\n";
     }

    std::vector<VkPresentModeKHR> present_modes;//for storing modes
    present_modes.resize(present_modes_count);
    resultp = vkGetPhysicalDeviceSurfacePresentModesKHR(physical_device, presentation_surface, &present_modes_count, &present_modes[0]);
    if ((resultp != VK_SUCCESS) || (present_modes_count == 0))
    {
        std::cout << "cant get present modes storage\n";
        return false;
    }
    for (auto& current_present_mode : present_modes)//put present modes in current_present_mode
    {
        if (current_present_mode == desired_present_mode)
        {
            present_mode = desired_present_mode;//put it in present mode 
            return true;
        }
    }
    for (auto& current_present_mode : present_modes)
    {
        if (current_present_mode == VK_PRESENT_MODE_FIFO_KHR)
        {
            present_mode = VK_PRESENT_MODE_FIFO_KHR;
            return true;
        }
    }
    std::cout << "youur presentation surface " << presentation_surface;
    return true;

}
bool capabilitiesofpresentationsurface()
{
    using namespace VulkanCookbook;
    resultp = vkGetPhysicalDeviceSurfaceCapabilitiesKHR(physical_device, presentation_surface, &surface_capabilities);
    if (resultp != VK_SUCCESS)
    {
        std::cout << "could not get the capabilities of presentation surface\n";
        return false;
    }                            

    return true;
}
bool selectingnumberofswapchainimages()
{
    using namespace VulkanCookbook;
    number_of_images = surface_capabilities.minImageCount + 1; // in some case if max is unfortunately zero then jusrt give number_of_images some value so it gets it even if max image is zero
    if ((surface_capabilities.maxImageCount > 0) && (number_of_images > surface_capabilities.maxImageCount))
    { // check is max is > 0 ( which is always true) but some fucking device have max image 2 ansd min image also 2 so when min image +1 get greator than 0 we can check if max image is 2 or not if 2 then number_of_images gets greater than max

        number_of_images = surface_capabilities.maxImageCount; // here its saying shut the fuck up  number_of_images you are instructed and should obey maximage count of yop
    }
    return true;
}
bool choosingsizeofswapchainimages()
{
    using namespace VulkanCookbook;
    if (surface_capabilities.currentExtent.width == 0xFFFFFFFF)
    {                                // this 0xFFFFFFFF means some os chose window size based on swapchain images so check if our os is also that fool
        size_of_images = { 1280,720 }; // then set the size of image
        if (size_of_images.width < surface_capabilities.minImageExtent.width)
        {                                                                     // if our defined size of image is less than os's size
            size_of_images.width = surface_capabilities.minImageExtent.width; // assign it surface capabilities just give os's size dont interfere
        }
        else if (size_of_images.width > surface_capabilities.maxImageExtent.width)
        {
            size_of_images.width = surface_capabilities.maxImageExtent.width;
        }
        if (size_of_images.height < surface_capabilities.minImageExtent.height)
        {                                                                       // if our defined size of image is less than os's size
            size_of_images.height = surface_capabilities.minImageExtent.height; // assign it surface capabilities
        }
        else if (size_of_images.height > surface_capabilities.maxImageExtent.height)
        {
            size_of_images.height = surface_capabilities.maxImageExtent.height;
        }
    }
    else
    {
        size_of_images = surface_capabilities.currentExtent;
    }
    return true;
}
bool desiredusageofswapchainimages()
{
    using namespace VulkanCookbook;
    VkImageUsageFlags desired_usages = VK_IMAGE_USAGE_COLOR_ATTACHMENT_BIT;//just think liike it can be added colors to it in framebuffer
    VkImageUsageFlags image_usage = 0;
    image_usage = desired_usages & surface_capabilities.supportedUsageFlags;//seee that my window uses it or not 
    return desired_usages == image_usage;
    return true;
}
bool transformationofswapchainimages()
{
    using namespace VulkanCookbook;
    VkSurfaceTransformFlagBitsKHR desired_transform = VK_SURFACE_TRANSFORM_IDENTITY_BIT_KHR;//just means no transformastion in swapchain images is required 
    if (surface_capabilities.supportedTransforms & desired_transform)
    {
        surface_transform = desired_transform;//if supported transforms has our desried transform then put surface transform as desired transform
    }
    else
    {
        surface_transform = surface_capabilities.currentTransform;
    }
    return true;
}
bool formatofswapchainimages()
{ // like what and how and which color to use which data type
    using namespace VulkanCookbook;
    VkSurfaceFormatKHR desired_surface_format = {
        image_format,
        image_color_space };
    uint32_t formats_count = 0;
    resultp = vkGetPhysicalDeviceSurfaceFormatsKHR(physical_device, presentation_surface, &formats_count, nullptr);
    if ((resultp != VK_SUCCESS) || (formats_count == 0))
    {
        std::cout << "error no formats are there\n";
        return false;
    }
    surface_formats.resize(formats_count);
    resultp = vkGetPhysicalDeviceSurfaceFormatsKHR(physical_device, presentation_surface, &formats_count, &surface_formats[0]);
    if ((resultp != VK_SUCCESS) || (formats_count == 0))
    {
        std::cout << "couldnt enumerate surface formats\n";
        return false;
    }
    surface_formats.resize(formats_count);
    if ((surface_formats.size() == 1) && (surface_formats[0].format == VK_FORMAT_UNDEFINED)) // check if our surface formats has undefined then btw surface format can never be zero is zero then you are wrong in other thing
    {
        image_format = desired_surface_format.format;          // give image format our desired format
        image_color_space = desired_surface_format.colorSpace; // give color space our desired color space
        return true;
    }
    for (auto& surface_format : surface_formats)
    { // store our surfaceformats in suurface format
        if ((desired_surface_format.format == surface_format.format) && (desired_surface_format.colorSpace == surface_format.colorSpace))
        {                                                          // if our desired values is equal to the surface values
            image_format = desired_surface_format.format;          // assign desired to image format
            image_color_space = desired_surface_format.colorSpace; // assign desired to color space
            return true;
        }
    }
    for (auto& surface_format : surface_formats)
    {
        if ((desired_surface_format.format == surface_format.format))
        {                                                  // check if our desired surface format is equal to the surface format which is given by the os
            image_format = desired_surface_format.format;  // assign desired to image format
            image_color_space = surface_format.colorSpace; // just give the color space of our surface format like if we are sure image format is provided but color space is not formatted
            std::cout << "desired combination of format is supported but no colorspace ";
            return true;
        }
    }
    image_format = surface_formats[0].format;
    image_color_space = surface_formats[0].colorSpace;
    std::cout << "desired is not supported selecting what the windows have";
    std::cout << "selecting format-";
    return true;
}

bool createswapchain()/////its zero btw thats why i am getting error
{
    using namespace VulkanCookbook;
    VkExtent2D image_size = size_of_images;
    VkImageUsageFlags image_usage = VK_IMAGE_USAGE_COLOR_ATTACHMENT_BIT; // idk whats it but book says desired usage
    VkSwapchainKHR old_swapchain = VK_NULL_HANDLE;                       // if there is a swapchain created previously store a handle to it or VK_NULL_HANDLE
    VkSwapchainCreateInfoKHR swapchain_create_info = {
        VK_STRUCTURE_TYPE_SWAPCHAIN_CREATE_INFO_KHR,
        nullptr,
        0,
        presentation_surface,
        number_of_images,
        image_format,
        image_color_space,
        image_size,
        1,
        VK_IMAGE_USAGE_COLOR_ATTACHMENT_BIT,
        VK_SHARING_MODE_EXCLUSIVE,
        0,
        nullptr,
        surface_transform,
        VK_COMPOSITE_ALPHA_OPAQUE_BIT_KHR,
        present_mode,
        VK_TRUE,
        old_swapchain };
    resultp = vkCreateSwapchainKHR(logical_device, &swapchain_create_info, nullptr, &swapchain);
    if ((resultp != VK_SUCCESS) || (swapchain == VK_NULL_HANDLE))
    {
        std::cout << "couldnt create a swapchain\n"; 
            std::cout << "swapchain" << swapchain << "\n";
        return false;
    }
    if (old_swapchain != VK_NULL_HANDLE) // if something is in old_swapchain that happens when new image gets added to queue
    {
        vkDestroySwapchainKHR(logical_device, old_swapchain, nullptr);
        old_swapchain = VK_NULL_HANDLE;
    }

    return true;
}
bool gettinghandlesofswapchain() // safe all from her
{
    using namespace VulkanCookbook;
    uint32_t images_count = 0;
    resultp = vkGetSwapchainImagesKHR(logical_device, swapchain, &images_count, nullptr);//////////////////////////////this is whee i am getting error
    if ((resultp != VK_SUCCESS) || (images_count == 0))
    {
        std::cout << "cant get number of swapchain images";
        return false;
    } // dont look confused i made swapchain_images global vector idk why
    swapchain_images.resize(images_count);
    resultp = vkGetSwapchainImagesKHR(logical_device, swapchain, &images_count, &swapchain_images[0]); // like now we are getting handles of swapchain image
    if ((resultp != VK_SUCCESS) || (images_count == 0))
    {
        std::cout << "cant store swapchain images";
        return false;
    }
    return true;
    
}
bool creatingswapchainimageviews() {
    using namespace VulkanCookbook;
    swapchain_image_views.resize(swapchain_images.size());
    for (size_t i = 0; i < swapchain_images.size(); i++) {
        VkImageViewCreateInfo image_create_info{};
        image_create_info.sType = VK_STRUCTURE_TYPE_IMAGE_VIEW_CREATE_INFO;
        image_create_info.image = swapchain_images[i];
        image_create_info.viewType = VK_IMAGE_VIEW_TYPE_2D;
        image_create_info.format = image_format;
        image_create_info.components.r = VK_COMPONENT_SWIZZLE_IDENTITY;
        image_create_info.components.g = VK_COMPONENT_SWIZZLE_IDENTITY;
        image_create_info.components.b = VK_COMPONENT_SWIZZLE_IDENTITY;
        image_create_info.components.a = VK_COMPONENT_SWIZZLE_IDENTITY;
        image_create_info.subresourceRange.aspectMask = VK_IMAGE_ASPECT_COLOR_BIT;
        image_create_info.subresourceRange.baseMipLevel = 0;
        image_create_info.subresourceRange.levelCount = 1;
        image_create_info.subresourceRange.baseArrayLayer = 0;
        image_create_info.subresourceRange.layerCount = 1;
        resultp = vkCreateImageView(logical_device, &image_create_info, nullptr, &swapchain_image_views[i]);
        if (resultp != VK_SUCCESS) {
            std::cout << " cant get image views \n";
            return false;
        }
    }
    return true;
}
bool creatingsemaphoreimg()
{
    using namespace VulkanCookbook;
    VkSemaphoreCreateInfo swapchain_semaphore_create_info = {
        VK_STRUCTURE_TYPE_SEMAPHORE_CREATE_INFO,
        nullptr,
        0 };
    resultp = vkCreateSemaphore(logical_device, &swapchain_semaphore_create_info, nullptr, &imageavailablesemaphore);
    resultp1 = vkCreateSemaphore(logical_device, &swapchain_semaphore_create_info, nullptr, &renderfinishedsemaphore);
    if (VK_SUCCESS != resultp)
    {
        std::cout << "error creating semaphores<\n";
        return false;
    }
    if (resultp1 != VK_SUCCESS)
    {
        std::cout << "error creating render finished semaphore\n";
        return false;
    }
    return true;
}
bool creatingfenceimg()                // same like semaphore but here the commands after getting executed from queue to gpu if we want the cpu to know that this command is executed we can use fence
{                                   // it also have sign aled and unsignaled condition example we have cmd buffer it executes in transfer queue and along with it fence is attached if we take a screenshot
    using namespace VulkanCookbook; // now untill the fence is signaled which will happen after that queue is executed untill then cpu waits idle so we after have screeenshot with correct sequqence
    VkFenceCreateInfo swapchain_fence_create_info{};
    swapchain_fence_create_info.sType = VK_STRUCTURE_TYPE_FENCE_CREATE_INFO;
    swapchain_fence_create_info.flags = VK_FENCE_CREATE_SIGNALED_BIT;
    swapchain_fence_create_info.pNext = 0;
    resultp = vkCreateFence(logical_device, &swapchain_fence_create_info, nullptr, &inflightfence);
    if (VK_SUCCESS != resultp)
    {
        std::cout << "could'nt create fence\n";
        return false;
    }

    return true;
}
bool acquiringswapchainimages()
{
    using namespace VulkanCookbook;
    // dont look confused semaphore fence and image index i made them global variables so others can use it
    //in loop i am supposed to do alll these but wait untill the rendering is done like this
    std::vector <VkFence>inflightfences;
    inflightfences = { inflightfence };
    vkWaitForFences(logical_device, static_cast<uint32_t>(inflightfences.size()), &inflightfences[0], VK_TRUE, UINT64_MAX);
    vkDeviceWaitIdle(logical_device);
    vkResetFences(logical_device, 1, &inflightfences[0]);
    resultp = vkAcquireNextImageKHR(logical_device, swapchain, 2000000000, imageavailablesemaphore, VK_NULL_HANDLE, &image_index); // vkacquirenextimagekhr means it gives index of image which is free means when the presentation is over then it gives that index to repeat the swapchain and we givw it a image available semaphore
   //so imageavailablesemaphore is signaled from here like next image is ready 
    switch (resultp)
    {
    case VK_SUCCESS:
    case VK_SUBOPTIMAL_KHR:
        return true;
    default:
        return false;
    }
    return true;
}
bool presentinganimage()
{
    using namespace VulkanCookbook;
    std::vector<VkSwapchainKHR> swapchains;
    swapchains = { swapchain };
    std::vector<VkSemaphore>waitsignalsemaphores;
    waitsignalsemaphores = { renderfinishedsemaphore };
    std::vector<uint32_t> image_indices;//see its having swapchain count
    image_indices.resize(swapchains.size());
    image_indices[0] = image_index;
    VkPresentInfoKHR present_info = {
        VK_STRUCTURE_TYPE_PRESENT_INFO_KHR,
        nullptr,
        static_cast<uint32_t>(waitsignalsemaphores.size()),//its waiting on semaphore by which is signaled after vkqueue submit
        waitsignalsemaphores.size() > 0 ? &waitsignalsemaphores[0] : nullptr,//here its waiting for semaphore which is signaled by vkqueuesubmit 
        static_cast<uint32_t>(swapchains.size()),
        swapchains.size() > 0 ? &swapchains[0] : nullptr,
        swapchains.size() > 0 ? &image_indices[0] : nullptr,
        nullptr
    };
    resultp = vkQueuePresentKHR(present_queue, &present_info);
    switch (resultp)
    {
    case VK_SUCCESS:
        return true;
    default:
        return false;
    }
    
}