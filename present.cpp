#define VK_USE_PLATFORM_WIN32_KHR
#define VK_NO_PROTOTYPES
#include <iostream>
#include <vector>
#include <string>
#include "present.h"
#include "instance.h"
#include "device.h"
VkResult resultp = VK_SUCCESS;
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
VkSemaphore semaphore;
VkFence fence;
std::vector<VkImage> swapchain_images;
uint32_t image_index;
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
{
    using namespace VulkanCookbook;
    struct WindowParameters
    {
#ifdef VK_USE_PLATFORM_WIN32_KHR
        HINSTANCE HInstance;
        HWND HWnd;
#elif VK_USE_PLATFORM_XLIB_KHR
        HINSTANCE HInstance;
        HWND HWnd;
#elif VK_USE_PLATFORM_XCB_KHR
        xcb_connection_t* connection;
        xcb_window_t Window;
#endif
    };


    WindowParameters window_parameters{};
    const wchar_t class_name[] = L"sample";
    window_parameters.HInstance = GetModuleHandle(nullptr);
    WNDCLASSW wc{};
    wc.lpfnWndProc = WindowProc;
    wc.hInstance = window_parameters.HInstance;
    wc.lpszClassName = class_name;
    wc.hCursor = LoadCursor(nullptr, IDC_ARROW);

    if (!RegisterClassW(&wc))
    {
        std::cout << "RegisterClassW failed: " << GetLastError() << "\n";
        return false;
    }
    window_parameters.HWnd = CreateWindowExW(
        0,
        class_name,
        L"Vulkan Window",
        WS_OVERLAPPEDWINDOW,
        CW_USEDEFAULT, CW_USEDEFAULT,
        1280,720,
        nullptr, nullptr,
        window_parameters.HInstance,
        nullptr);
    if (window_parameters.HWnd == nullptr)
    {
        std::cout << "CreateWindowExW failed: " << GetLastError() << "\n";
        return false;
    }

    ShowWindow(window_parameters.HWnd, SW_SHOW);
    UpdateWindow(window_parameters.HWnd); // Optional but good practice
    MSG msg;
    while (GetMessage(&msg, NULL, 0, 0))
    {
        TranslateMessage(&msg);
        DispatchMessage(&msg);
    }



#ifdef VK_USE_PLATFORM_WIN32_KHR
    VkWin32SurfaceCreateInfoKHR surface_create_info = {
        VK_STRUCTURE_TYPE_WIN32_SURFACE_CREATE_INFO_KHR,
        nullptr,
        0,
        window_parameters.HInstance,
        window_parameters.HWnd };
    VkResult result = vkCreateWin32SurfaceKHR(instance, &surface_create_info, nullptr, &presentation_surface);
#elif defined VK_USE_PLATFORM_XLIB_KHR
    VkXlibSurfaceCreateInfoKHR surface_create_info = {
        VK_STRUCTURE_TYPE_XLIB_SURFACE_CREATE_INFO_KHR,
        nullptr,
        0,
        window_parameters.Dpy,
        window_parameters.Window };
    VkResult result = vkCreateXlibSurfaceKHR(instance, &surface_create_info, nullptr, &presentation_surface);
#elif defined VK_USE_PLATFORM_XCB_KHR
    VkXcbSurfaceCreateInfoKHR surface_create_info = {
        VK_STRUCTURE_TYPE_XCB_SURFACE_CREATE_INFO_KHR,
        nullptr,
        0,
        window_parameters.Connection,
        window_parameters.Window };
    VkResult result = vkCreateXcbSurfaceKHR(instance, &surface_create_info, nullptr, &presentation_surface);
#endif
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

    uint32_t queue_family_index = 0;
    for (uint32_t INDEX = 0; INDEX < static_cast<uint32_t>(queue_families.size()); INDEX++)
    {
        VkBool32 presentation_supported = VK_FALSE;
        VkResult result = vkGetPhysicalDeviceSurfaceSupportKHR(physical_device, INDEX, presentation_surface, &presentation_supported);
        if ((VK_SUCCESS == result) && (VK_TRUE == presentation_supported))
        {
            queue_family_index = INDEX;
            return true;
        }
    }
    return true;
}
bool selectingdesiredpresentationmode()
{
    using namespace VulkanCookbook;
    VkPresentModeKHR desired_present_mode = VK_PRESENT_MODE_MAILBOX_KHR;
    uint32_t present_modes_count = 0;
    resultp = vkGetPhysicalDeviceSurfacePresentModesKHR(physical_device, presentation_surface, &present_modes_count, nullptr);
    if ((resultp != VK_SUCCESS) || present_modes_count == 0)
    {
        std::cout << " cant get present modes \n";
        return false;
    }
    else
    {
        std::cout << "your present modes count is" << " " << present_modes_count << "\n";
    }
    std::vector<VkPresentModeKHR> present_modes;
    present_modes.resize(present_modes_count);
    resultp = vkGetPhysicalDeviceSurfacePresentModesKHR(physical_device, presentation_surface, &present_modes_count, &present_modes[0]);
    if ((resultp != VK_SUCCESS) || (present_modes_count == 0))
    {
        std::cout << "cant get present modes storage\n";
        return false;
    }
    for (auto& current_present_mode : present_modes)
    {
        if (current_present_mode == desired_present_mode)
        {
            present_mode = desired_present_mode;
            return true;
        }
    }
    std::cout << "desired present mode not supported . selecting default FIFO mode\n";
    for (auto& current_present_mode : present_modes)
    {
        if (current_present_mode == VK_PRESENT_MODE_FIFO_KHR)
        {
            present_mode = VK_PRESENT_MODE_FIFO_KHR;
            return true;
        }
    }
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
        size_of_images = { 640, 480 }; // then set the size of image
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
    VkImageUsageFlags desired_usages = VK_IMAGE_USAGE_COLOR_ATTACHMENT_BIT;
    VkImageUsageFlags image_usage = 0;
    image_usage = desired_usages & surface_capabilities.supportedUsageFlags;
    return desired_usages == image_usage;
    return true;
}
bool transformationofswapchainimages()
{
    using namespace VulkanCookbook;
    VkSurfaceTransformFlagBitsKHR desired_transform = VK_SURFACE_TRANSFORM_IDENTITY_BIT_KHR;
    if (surface_capabilities.supportedTransforms & desired_transform)
    {
        surface_transform = desired_transform;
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
    std::cout << "selecting format --------------------------------------------------------";
    return true;
}

bool createswapchain()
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
        image_usage,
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
        std::cout << "couldnt create a swapchain--------------------------------------------------------------------------------------------\n";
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
bool acquiringswapchainimages()
{
    using namespace VulkanCookbook;                                                                        // dont look confused semaphore fence and image index i made them global variables so others can use it
    resultp = vkAcquireNextImageKHR(logical_device, swapchain, 2000000000, semaphore, fence, &image_index); // vkacquirenextimagekhr means it gives index of image which is free means when the presentation is over then it gives that index to repeat the swapchain and we givw it a image available semaphore
    switch (resultp)
    {
    case VK_SUCCESS:
    case VK_SUBOPTIMAL_KHR:
        return true;
    default:
        return false;
    }
    std::cout << "you device 2 " << device_properties.deviceName;
    return true;
}
bool presentinganimage()
{
    using namespace VulkanCookbook;
    std::vector<VkSemaphore> rendering_semaphores;
    rendering_semaphores = { semaphore };

    std::vector<VkSwapchainKHR> swapchains;
    swapchains = { swapchain };
    std::vector<uint32_t> image_indices;
    image_indices.resize(swapchains.size());
    VkPresentInfoKHR present_info = {
        VK_STRUCTURE_TYPE_PRESENT_INFO_KHR,
        nullptr,
        static_cast<uint32_t>(rendering_semaphores.size()),
        rendering_semaphores.size() > 0 ? &rendering_semaphores[0] : nullptr,
        static_cast<uint32_t>(swapchains.size()),
        swapchains.size() > 0 ? &swapchains[0] : nullptr,
        swapchains.size() > 0 ? &image_indices[0] : nullptr,
        nullptr

    };
    resultp = vkQueuePresentKHR(graphics_queue, &present_info);
    switch (resultp)
    {
    case VK_SUCCESS:
        return true;
    default:
        return false;
    }
    std::cout << rendering_semaphores.size();
}