#define VK_USE_PLATFORM_WIN32_KHR
#define VK_NO_PROTOTYPES
#include <iostream>
#include <vector>
#include <string>
#include "imagebuffer.h"
#include "buffer.h"
#include "device.h"
VkExtent3D size; // size of an image
VkImage image;            // it stores the handle of created image // creating an image
VkResult resultib = VK_SUCCESS;
VkImage storage_image;    // it stores the handle of created image // storage image
VkImage input_attachment; // it stores the handle of created image // storage image
VkCommandBuffer command_buffer;
VkImageAspectFlags aspect;
VkDeviceSize offset;                       // memory region that should be mapped and packed from cpu its our source which will be from cpu
VkDeviceSize data_size;                    // size of data to be packed from cpu to the memory object of gp
bool creatinganimage() // images are data that we can store in 1d,2d,3d
{                      // we are here selecting size and format of image dont think too deep we are just setting size and its inteded usage
    using namespace VulkanCookbook;
    //   VkExtent3D size ;//size of an image
    uint32_t num_mipmaps = 0; // use same for storage
    uint32_t num_layers = 1;  // use same for storage
    VkSampleCountFlagBits samples = VK_SAMPLE_COUNT_1_BIT;
    VkSampleCountFlagBits samples_storage_image = VK_SAMPLE_COUNT_1_BIT;
    VkSampleCountFlagBits samples_attachment_image = VK_SAMPLE_COUNT_1_BIT;
    VkImageUsageFlags usage_scenarios = VK_IMAGE_USAGE_SAMPLED_BIT;
    VkImageUsageFlags usage_scenarios_for_storage_image = VK_IMAGE_USAGE_STORAGE_BIT;
    VkImageUsageFlags usage_scenarios_for_attachment_image = VK_IMAGE_USAGE_INPUT_ATTACHMENT_BIT;
    VkImageType type_storage_image = VK_IMAGE_TYPE_2D;
    VkImageType type_attachment_image = VK_IMAGE_TYPE_2D;
    VkImageType type = VK_IMAGE_TYPE_2D;
    VkImageCreateInfo image_create_info = {
        VK_STRUCTURE_TYPE_IMAGE_CREATE_INFO,
        nullptr,
        VK_IMAGE_CREATE_CUBE_COMPATIBLE_BIT,
        type,
        format,
        size,
        num_mipmaps,
        num_layers,
        samples,
        VK_IMAGE_TILING_OPTIMAL,
        usage_scenarios,
        VK_SHARING_MODE_EXCLUSIVE,
        0,
        nullptr,
        VK_IMAGE_LAYOUT_UNDEFINED

    };
    VkImageCreateInfo storage_image_create_info = {
        VK_STRUCTURE_TYPE_IMAGE_CREATE_INFO,
        nullptr,
        VK_IMAGE_CREATE_CUBE_COMPATIBLE_BIT,
        type_storage_image,
        format,
        size,
        num_mipmaps,
        num_layers,
        samples_storage_image,
        VK_IMAGE_TILING_OPTIMAL,
        usage_scenarios_for_storage_image,
        VK_SHARING_MODE_EXCLUSIVE,
        0,
        nullptr,
        VK_IMAGE_LAYOUT_UNDEFINED

    };
    VkImageCreateInfo attachment_image_create_info = {
        VK_STRUCTURE_TYPE_IMAGE_CREATE_INFO,
        nullptr,
        VK_IMAGE_CREATE_CUBE_COMPATIBLE_BIT,
        type_attachment_image,
        format,
        size,
        num_mipmaps,
        num_layers,
        samples_attachment_image,
        VK_IMAGE_TILING_OPTIMAL,
        usage_scenarios_for_attachment_image,
        VK_SHARING_MODE_EXCLUSIVE,
        0,
        nullptr,
        VK_IMAGE_LAYOUT_UNDEFINED

    };
    resultib = vkCreateImage(logical_device, &image_create_info, nullptr, &image);
    if (resultib != VK_SUCCESS)
    {
        std::cout << "couldnt acquire created image \n";
        return false;
    }
    else
    {
        return true;
    }
    resultib = vkCreateImage(logical_device, &storage_image_create_info, nullptr, &storage_image);
    if (resultib != VK_SUCCESS)
    {
        std::cout << "couldnnt acquire created storage image\n";
        return false;
    }
    else
    {
        return true;
    }
    resultib = vkCreateImage(logical_device, &attachment_image_create_info, nullptr, &input_attachment);
    if (resultib != VK_SUCCESS)
    {
        std::cout << "couldnnt acquire created storage image\n";
        return false;
    }
    else
    {
        return true;
    }

    return true;
}
bool allocatingandbinding() // its like images alo need to have memory of its own like buffers
{
    using namespace VulkanCookbook;
    for (uint32_t type = 0; type < physical_device_memory_properties.memoryTypeCount; type++)
    { // here we took type 0 so every memory type count we will iterate we will loop untill all memory type in physical device count which is basically a array so we will iterate untill all memory type counts get included we will get type - 1 total count of types at last
        if ((memory_requirements.memoryTypeBits & (1 << type)) && ((physical_device_memory_properties.memoryTypes[type].propertyFlags & memory_properties) == memory_properties))
        {
            VkMemoryAllocateInfo buffer_memory_allocate_info = {
                VK_STRUCTURE_TYPE_MEMORY_ALLOCATE_INFO,
                nullptr,
                memory_requirements.size,
                type };
            resultib = vkAllocateMemory(logical_device, &buffer_memory_allocate_info, nullptr, &memory_object);
            if (VK_SUCCESS == resultib)
            {
                break;
            }
        }
    }
    for (uint32_t type = 0; type < physical_device_memory_properties.memoryTypeCount; type++)
    { // here we took type 0 so every memory type count we will iterate we will loop untill all memory type in physical device count which is basically a array so we will iterate untill all memory type counts get included we will get type - 1 total count of types at last
        if ((memory_requirements.memoryTypeBits & (1 << type)) && ((physical_device_memory_properties.memoryTypes[type].propertyFlags & memory_properties) == memory_properties))
        {
            VkMemoryAllocateInfo buffer_memory_allocate_info = {
                VK_STRUCTURE_TYPE_MEMORY_ALLOCATE_INFO,
                nullptr,
                memory_requirements.size,
                type };
            resultib = vkAllocateMemory(logical_device, &buffer_memory_allocate_info, nullptr, &memory_object_for_storage_image);
            if (VK_SUCCESS == resultib)
            {
                break;
            }
        }
    }
    for (uint32_t type = 0; type < physical_device_memory_properties.memoryTypeCount; type++)
    { // here we took type 0 so every memory type count we will iterate we will loop untill all memory type in physical device count which is basically a array so we will iterate untill all memory type counts get included we will get type - 1 total count of types at last
        if ((memory_requirements.memoryTypeBits & (1 << type)) && ((physical_device_memory_properties.memoryTypes[type].propertyFlags & memory_properties) == memory_properties))
        {
            VkMemoryAllocateInfo buffer_memory_allocate_info = {
                VK_STRUCTURE_TYPE_MEMORY_ALLOCATE_INFO,
                nullptr,
                memory_requirements.size,
                type };
            resultib = vkAllocateMemory(logical_device, &buffer_memory_allocate_info, nullptr, &memory_object_for_attachment_image);
            if (VK_SUCCESS == resultib)
            {
                break;
            }
        }
    }
    if (VK_NULL_HANDLE == memory_object)
    {
        std::cout << "couldnot allocate memory for image\n";
        return false;
    }
    if (VK_NULL_HANDLE == memory_object_for_storage_image)
    {
        std::cout << "couldnot allocate memory for storage image\n";
        return false;
    }
    resultib = vkBindImageMemory(logical_device, image, memory_object, 0);
    if (VK_SUCCESS != resultib)
    {
        std::cout << "couldnt bind image memory\n";
        return false;
    }
    resultib = vkBindImageMemory(logical_device, storage_image, memory_object_for_storage_image, 0);
    if (VK_SUCCESS != resultib)
    {
        std::cout << "couldnt bind storage image memory\n";
        return false;
    }
    return true;
}
bool settingimagememorybarrier() // there are many ways we can images so ffor changing them after somepoint we use image barrier
{
    using namespace VulkanCookbook;
    struct ImageTransition
    {
        VkImage image;
        VkAccessFlags CurrentAccess; // type of memory operation we want to perform
        VkAccessFlags NewAccess;
        VkImageLayout CurrentLayout; // images when they areused other way there layout(memory) changes so we change them too
        VkImageLayout NewLayout;
        uint32_t CurrentQueueFamily;
        uint32_t NewQueueFamily;
        VkImageAspectFlags Aspect; // color,depth,stencil
    };
    std::vector<ImageTransition> image_transitions;
    image_transitions = { {image, VK_ACCESS_INDIRECT_COMMAND_READ_BIT, VK_ACCESS_INDEX_READ_BIT, VK_IMAGE_LAYOUT_UNDEFINED, VK_IMAGE_LAYOUT_UNDEFINED, VK_QUEUE_FAMILY_IGNORED, VK_QUEUE_FAMILY_IGNORED, VK_IMAGE_ASPECT_COLOR_BIT} };
    std::vector<VkImageMemoryBarrier> image_memory_barriers;
    for (auto& image_transition : image_transitions)
    {
        image_memory_barriers.push_back({ VK_STRUCTURE_TYPE_IMAGE_MEMORY_BARRIER,
                                         nullptr,
                                         image_transition.CurrentAccess,
                                         image_transition.NewAccess,
                                         image_transition.CurrentLayout,
                                         image_transition.NewLayout,
                                         image_transition.CurrentQueueFamily,
                                         image_transition.NewQueueFamily,
                                         image_transition.image,
                                         {image_transition.Aspect,
                                          0,
                                          VK_REMAINING_MIP_LEVELS,
                                          0,
                                          VK_REMAINING_ARRAY_LAYERS}

            });
    }
    VkPipelineStageFlags generating_stages = VK_PIPELINE_STAGE_TOP_OF_PIPE_BIT; // here store values representing pipeline stage that was using before barrier
    VkPipelineStageFlags consuming_stages = VK_PIPELINE_STAGE_TOP_OF_PIPE_BIT;  // here store values representing pipeline stage that will be used after barrier
    if (image_memory_barriers.size() > 0)
    {
        vkCmdPipelineBarrier(command_buffer, generating_stages, consuming_stages, 0, 0, nullptr, 0, nullptr, static_cast<uint32_t>(image_memory_barriers.size()), &image_memory_barriers[0]);

        // memory barriers are used only when we are supposedto wait for operations like if command is given then for the other command i gyesss
    } // vkcmdpipelinebarrier is submitted to in cmdbuffer to queue it just wait other commands within that queue to some point and then executs others like its with queue not like semaphores
    return true;
}
bool creatingimageview()
{
    using namespace VulkanCookbook;
    VkImageViewType viewtype = VK_IMAGE_VIEW_TYPE_CUBE;
    //    VkImageAspectFlags aspect;
    VkImageView sampled_image_view;
    VkImageView storage_image_view;
    VkImageView attachment_image_view;
    VkImageViewCreateInfo image_view_create_info = {
        VK_STRUCTURE_TYPE_IMAGE_VIEW_CREATE_INFO,
        nullptr,
        0,
        image,
        viewtype,
        format,
        {
            VK_COMPONENT_SWIZZLE_IDENTITY,
            VK_COMPONENT_SWIZZLE_IDENTITY,
            VK_COMPONENT_SWIZZLE_IDENTITY,
            VK_COMPONENT_SWIZZLE_IDENTITY,
        },
        {aspect,
         0,
         VK_REMAINING_MIP_LEVELS,
         0,
         VK_REMAINING_ARRAY_LAYERS} };
    VkImageViewCreateInfo storage_image_view_create_info = {
        VK_STRUCTURE_TYPE_IMAGE_VIEW_CREATE_INFO,
        nullptr,
        0,
        storage_image,
        viewtype,
        format,
        {
            VK_COMPONENT_SWIZZLE_IDENTITY,
            VK_COMPONENT_SWIZZLE_IDENTITY,
            VK_COMPONENT_SWIZZLE_IDENTITY,
            VK_COMPONENT_SWIZZLE_IDENTITY,
        },
        {aspect,
         0,
         VK_REMAINING_MIP_LEVELS,
         0,
         VK_REMAINING_ARRAY_LAYERS} };
    VkImageViewCreateInfo attachment_image_view_create_info = {
        VK_STRUCTURE_TYPE_IMAGE_VIEW_CREATE_INFO,
        nullptr,
        0,
        input_attachment,
        viewtype,
        format,
        {
            VK_COMPONENT_SWIZZLE_IDENTITY,
            VK_COMPONENT_SWIZZLE_IDENTITY,
            VK_COMPONENT_SWIZZLE_IDENTITY,
            VK_COMPONENT_SWIZZLE_IDENTITY,
        },
        {aspect,
         0,
         VK_REMAINING_MIP_LEVELS,
         0,
         VK_REMAINING_ARRAY_LAYERS} };
    resultib = vkCreateImageView(logical_device, &image_view_create_info, nullptr, &sampled_image_view);
    if (VK_SUCCESS != resultib)
    {
        std::cout << " could create an storage image view\n";
        return false;
    }
    resultib = vkCreateImageView(logical_device, &storage_image_view_create_info, nullptr, &storage_image_view);
    if (VK_SUCCESS != resultib)
    {
        std::cout << " could create an storage image view\n";
        return false;
    }
    resultib = vkCreateImageView(logical_device, &attachment_image_view_create_info, nullptr, &attachment_image_view);
    if (VK_SUCCESS != resultib)
    {
        std::cout << " could create an storage image view\n";
        return false;
    }
    return true;
}
bool stagingresources()
{ // here like i created memory in cpu but i cant just right directly on gpu so we staging buffers to mediate tranfer of data which are writte in cpu side to host visible side ig in integrted gpu its not required but ihave rtx 2050 !!!!!!!!!!!!!!!!!!!!!!!!!!!!!
    // its here acting as intermediate which will take dat afrom cpu to gpu
    using namespace VulkanCookbook;
    void* data = 0;                                                                                        // its the actual data which i want in staging buffer like it contains data to which i will give it host visin=ble buffer
    void* local_pointer;                                                                                   // this thing will have the memory address of  that data of stagingbuffer not at all related to gpu memopry
    resultib = vkMapMemory(logical_device, memory_object_for_staging, offset, data_size, 0, &local_pointer); // here i am getting the local_pointer a adrees of the dsta which is cpu it now have the pointer of host visble memory
    if (VK_SUCCESS != resultib)
    { // like now i want to share data so memoryobject contains all i want so i wiill use it now with map memory its
        std::cout << "error in mapping memory\n";
        return false;
    }
    std::memcpy(local_pointer, data, data_size);      // its saying like copy data like vertex then copy them in local_pointers pointing address
    std::vector<VkMappedMemoryRange> memory_ranges = {// like its thr range ofmemory ofdevice ig
                                                      {
                                                          VK_STRUCTURE_TYPE_MAPPED_MEMORY_RANGE,
                                                          nullptr,
                                                          memory_object,
                                                          offset,
                                                          data_size} };
    resultib = vkFlushMappedMemoryRanges(logical_device, static_cast<uint32_t>(memory_ranges.size()), &memory_ranges[0]);
    if (VK_SUCCESS != resultib)
    {
        std::cout << "error in flushing mapping memory\n";
        return false;
    }
    vkUnmapMemory(logical_device, memory_object);
    return true;
}