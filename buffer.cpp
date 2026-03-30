#define VK_USE_PLATFORM_WIN32_KHR
#define VK_NO_PROTOTYPES
#include <iostream>
#include <vector>
#include <string>
#include "buffer.h"
#include "device.h"
VkBuffer buffer;
VkBuffer uniform_texel_buffer;
VkBuffer storage_texel_buffer;
VkBuffer staging_buffer;
VkBuffer staging_dst_buffer;
VkPhysicalDeviceMemoryProperties physical_device_memory_properties;
VkMemoryRequirements memory_requirements;                           // memory requirements we get requirements of that memory properties
VkMemoryRequirements memory_requirements_for_staging;               // requirements i will need for staging buffer
VkMemoryRequirements memory_requirements_for_dst_staging;           // requirements i will need for staging buffer
VkMemoryRequirements memory_requirements_for_uniform_texel;         // requirements i will need for staging buffer
VkMemoryRequirements memory_requirements_for_storage_texel;         // requirements i will need for staging buffer
VkDeviceMemory memory_object = VK_NULL_HANDLE;                      // idk but object should be null pointer
VkDeviceMemory memory_object_for_staging = VK_NULL_HANDLE;          // idk but object should be null pointer when we call vkallocate memory it gets populatec with everything we want like from now on we will use this
VkDeviceMemory memory_object_for_dst_staging = VK_NULL_HANDLE;      // idk but object should be null pointer
VkDeviceMemory memory_object_for_storage_image = VK_NULL_HANDLE;    // idk but object should be null pointer
VkDeviceMemory memory_object_for_attachment_image = VK_NULL_HANDLE; // idk but object should be null pointer
VkDeviceMemory memory_object_for_uniform_texel = VK_NULL_HANDLE;    // idk but object should be null pointer
VkDeviceMemory memory_object_for_storage_texel = VK_NULL_HANDLE;    // idk but object should be null pointer
VkMemoryPropertyFlagBits memory_properties = VK_MEMORY_PROPERTY_DEVICE_LOCAL_BIT;
VkMemoryPropertyFlagBits memory_property_for_staging = VK_MEMORY_PROPERTY_HOST_VISIBLE_BIT;
VkMemoryPropertyFlagBits memory_property_for_dst_staging = VK_MEMORY_PROPERTY_DEVICE_LOCAL_BIT;
VkMemoryPropertyFlagBits memory_property_for_uniform_texel = VK_MEMORY_PROPERTY_DEVICE_LOCAL_BIT;
VkMemoryPropertyFlagBits memory_property_for_storage_texel = VK_MEMORY_PROPERTY_DEVICE_LOCAL_BIT;
VkDeviceSize memory_offset;
VkDeviceSize memory_range;
VkFormat format = VK_FORMAT_R8G8B8A8_UNORM; // how the buffer should be viewed
VkResult resultb = VK_SUCCESS;
bool creatingbuffer()
{
    using namespace VulkanCookbook;
    VkDeviceSize size = sizeof(float);                             // see think of it in buffer sense just the size of data we want to store when creating a buffer
    VkBufferUsageFlags usage = VK_BUFFER_USAGE_UNIFORM_BUFFER_BIT; // it says that this buffer can be used as source to shaders like can give values like vertex just dint care about other bits
    VkBufferUsageFlags uniform_texel_usage = VK_BUFFER_USAGE_UNIFORM_TEXEL_BUFFER_BIT;
    VkBufferUsageFlags storage_texel_usage = VK_BUFFER_USAGE_STORAGE_TEXEL_BUFFER_BIT;
    VkBufferCreateInfo buffer_create_info = {
        VK_STRUCTURE_TYPE_BUFFER_CREATE_INFO,
        nullptr,
        0,
        size,
        usage,
        VK_SHARING_MODE_EXCLUSIVE, // its like whether queues from different family can access this buffer or not this bit says no and only one queue can access this buffer at a time
        0,
        nullptr };
    VkBufferCreateInfo uniform_texel_buffer_create_info = {
        VK_STRUCTURE_TYPE_BUFFER_CREATE_INFO,
        nullptr,
        0,
        size,
        uniform_texel_usage,
        VK_SHARING_MODE_EXCLUSIVE, // its like whether queues from different family can access this buffer or not this bit says no and only one queue can access this buffer at a time
        0,
        nullptr };
    VkBufferCreateInfo storage_texel_buffer_create_info = {
        VK_STRUCTURE_TYPE_BUFFER_CREATE_INFO,
        nullptr,
        0,
        size,
        storage_texel_usage,
        VK_SHARING_MODE_EXCLUSIVE, // its like whether queues from different family can access this buffer or not this bit says no and only one queue can access this buffer at a time
        0,
        nullptr };

    resultb = vkCreateBuffer(logical_device, &buffer_create_info, nullptr, &buffer);
    if (VK_SUCCESS != resultb)
    {
        std::cout << "cant create buffer\n";
        return false;
    }
    resultb = vkCreateBuffer(logical_device, &uniform_texel_buffer_create_info, nullptr, &uniform_texel_buffer);
    if (VK_SUCCESS != resultb)
    {
        std::cout << "cant create  uniform texel buffer\n";
        return false;
    }
    resultb = vkCreateBuffer(logical_device, &storage_texel_buffer_create_info, nullptr, &storage_texel_buffer);
    if (VK_SUCCESS != resultb)
    {
        std::cout << "cant create  uniform texel buffer\n";
        return false;
    }
    //////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
    // now let us do the same for staging buffer
    VkDeviceSize size_staging = sizeof(float);
    VkBufferUsageFlags usage_staging = VK_BUFFER_USAGE_TRANSFER_SRC_BIT;
    VkBufferCreateInfo buffer_create_info_staging = {
        VK_STRUCTURE_TYPE_BUFFER_CREATE_INFO,
        nullptr,
        0,
        size_staging,
        usage_staging,
        VK_SHARING_MODE_EXCLUSIVE,
        0,
        nullptr

    };
    resultb = vkCreateBuffer(logical_device, &buffer_create_info_staging, nullptr, &staging_buffer);
    if (VK_SUCCESS != resultb)
    {
        std::cout << "cant create staging buffer\n";
        return false;
    }
    return true;
    ///////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
    // now let us do the same for buffer which is going to accept the data from staging buffer
    VkDeviceSize size_dst_staging = sizeof(float);
    VkBufferUsageFlags usage_dst_staging = VK_BUFFER_USAGE_TRANSFER_DST_BIT;
    VkBufferCreateInfo buffer_create_info_dst_staging = {
        VK_STRUCTURE_TYPE_BUFFER_CREATE_INFO,
        nullptr,
        0,
        size_dst_staging,
        usage_dst_staging,
        VK_SHARING_MODE_EXCLUSIVE,
        0,
        nullptr };
    resultb = vkCreateBuffer(logical_device, &buffer_create_info_staging, nullptr, &staging_dst_buffer);
    if (VK_SUCCESS != resultb)
    {
        std::cout << "cant create dst staging buffer\n";
        return false;
    }
    return true;
}
bool allocatingandbindingmemory()
{
    using namespace VulkanCookbook;
    vkGetPhysicalDeviceMemoryProperties(physical_device, &physical_device_memory_properties);                    // we are getting memory in physical device which the memory from which we can allocate memory for buffer like we are getting properties of physical device memory jut we will get size , number of heaps i g for staging here its no need
    vkGetBufferMemoryRequirements(logical_device, buffer, &memory_requirements);                                 // we are getting requirements to assign memory to allocate memeory
    vkGetBufferMemoryRequirements(logical_device, staging_buffer, &memory_requirements_for_staging);             // now that last parameter will store the memory requiremnts
    vkGetBufferMemoryRequirements(logical_device, uniform_texel_buffer, &memory_requirements_for_uniform_texel); // now that last parameter will store the memory requiremnts
    // here memory types we are getting properties of physical device
    // now iterate over available physical Device memory types which are in memorytype count
    for (uint32_t type = 0; type < physical_device_memory_properties.memoryTypeCount; type++)
    { // here we took type 0 so every memory type count we will iterate we will loop untill all memory type in physical device count which is basically a array so we will iterate untill all memory type counts get included we will get type - 1 total count of types at last
        if ((memory_requirements.memoryTypeBits & (1 << type)) && ((physical_device_memory_properties.memoryTypes[type].propertyFlags & memory_properties) == memory_properties))
        {
            VkMemoryAllocateInfo buffer_memory_allocate_info = {
                VK_STRUCTURE_TYPE_MEMORY_ALLOCATE_INFO,
                nullptr,
                memory_requirements.size,
                type };
            resultb = vkAllocateMemory(logical_device, &buffer_memory_allocate_info, nullptr, &memory_object); // now memory object is populated with buffer which is device local
            if (VK_SUCCESS == resultb)
            {
                break;
            }
        }
    }
    for (uint32_t type = 0; type < physical_device_memory_properties.memoryTypeCount; type++)
    { // here we took type 0 so every memory type count we will iterate we will loop untill all memory type in physical device count which is basically a array so we will iterate untill all memory type counts get included we will get type - 1 total count of types at last
        if ((memory_requirements_for_staging.memoryTypeBits & (1 << type)) && ((physical_device_memory_properties.memoryTypes[type].propertyFlags & memory_property_for_staging) == memory_property_for_staging))
        {
            VkMemoryAllocateInfo buffer_memory_allocate_info_for_staging = {
                VK_STRUCTURE_TYPE_MEMORY_ALLOCATE_INFO,
                nullptr,
                memory_requirements_for_staging.size,
                type };
            resultb = vkAllocateMemory(logical_device, &buffer_memory_allocate_info_for_staging, nullptr, &memory_object_for_staging); // now memory object is populated with buffer which is host visible
            if (VK_SUCCESS == resultb)
            {
                break;
            }
        }
    }
    for (uint32_t type = 0; type < physical_device_memory_properties.memoryTypeCount; type++)
    { // here we took type 0 so every memory type count we will iterate we will loop untill all memory type in physical device count which is basically a array so we will iterate untill all memory type counts get included we will get type - 1 total count of types at last
        if ((memory_requirements_for_dst_staging.memoryTypeBits & (1 << type)) && ((physical_device_memory_properties.memoryTypes[type].propertyFlags & memory_property_for_dst_staging) == memory_property_for_dst_staging))
        {
            VkMemoryAllocateInfo buffer_memory_allocate_info_for_dst_staging = {
                VK_STRUCTURE_TYPE_MEMORY_ALLOCATE_INFO,
                nullptr,
                memory_requirements_for_dst_staging.size,
                type };
            resultb = vkAllocateMemory(logical_device, &buffer_memory_allocate_info_for_dst_staging, nullptr, &memory_object_for_dst_staging); // now memory object is populated with buffer which is host visible
            if (VK_SUCCESS == resultb)
            {
                break;
            }
        }
    }
    for (uint32_t type = 0; type < physical_device_memory_properties.memoryTypeCount; type++)
    { // here we took type 0 so every memory type count we will iterate we will loop untill all memory type in physical device count which is basically a array so we will iterate untill all memory type counts get included we will get type - 1 total count of types at last
        if ((memory_requirements_for_uniform_texel.memoryTypeBits & (1 << type)) && ((physical_device_memory_properties.memoryTypes[type].propertyFlags & memory_property_for_uniform_texel) == memory_property_for_uniform_texel))
        {
            VkMemoryAllocateInfo buffer_memory_allocate_info_for_uniform_texel = {
                VK_STRUCTURE_TYPE_MEMORY_ALLOCATE_INFO,
                nullptr,
                memory_requirements_for_uniform_texel.size,
                type };
            resultb = vkAllocateMemory(logical_device, &buffer_memory_allocate_info_for_uniform_texel, nullptr, &memory_object_for_uniform_texel); // now memory object is populated with buffer which is host visible
            if (VK_SUCCESS == resultb)
            {
                break;
            }
        }
    }
    for (uint32_t type = 0; type < physical_device_memory_properties.memoryTypeCount; type++)
    { // here we took type 0 so every memory type count we will iterate we will loop untill all memory type in physical device count which is basically a array so we will iterate untill all memory type counts get included we will get type - 1 total count of types at last
        if ((memory_requirements_for_storage_texel.memoryTypeBits & (1 << type)) && ((physical_device_memory_properties.memoryTypes[type].propertyFlags & memory_property_for_storage_texel) == memory_property_for_storage_texel))
        {
            VkMemoryAllocateInfo buffer_memory_allocate_info_for_storage_texel = {
                VK_STRUCTURE_TYPE_MEMORY_ALLOCATE_INFO,
                nullptr,
                memory_requirements_for_storage_texel.size,
                type };
            resultb = vkAllocateMemory(logical_device, &buffer_memory_allocate_info_for_storage_texel, nullptr, &memory_object_for_storage_texel); // now memory object is populated with buffer which is host visible
            if (VK_SUCCESS == resultb)
            {
                break;
            }
        }
    }
    return true;
}
// THIS IS MEMORY BARRIER FOR DESTINATION BUFFER/////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
// bool settingmemorybarrier()//buffers can be used as source of imformation which we can bind to pipeline and use shaders or we can store information from shaders
//{//there are many types of uses of a buffer we have to say that to driver so for this purpose there are memory buffer
// using namespace VulkanCookbook;
// return true;
//}
bool creatingbufferview()
{
    using namespace VulkanCookbook;
    VkBufferViewCreateInfo buffer_view_create_info = {
        VK_STRUCTURE_TYPE_BUFFER_VIEW_CREATE_INFO,
        nullptr,
        0,
        buffer,
        format,
        memory_offset,
        memory_range };
    VkBufferView buffer_view; // now to store the view
    resultb = vkCreateBufferView(logical_device, &buffer_view_create_info, nullptr, &buffer_view);
    if (resultb != VK_SUCCESS)
    {
        std::cout << "cant create buffer view\n";
        return false;
    }
    else
    {
        return true;
    }
    VkBufferViewCreateInfo uniform_texel_buffer_view_create_info = {
        VK_STRUCTURE_TYPE_BUFFER_VIEW_CREATE_INFO,
        nullptr,
        0,
        uniform_texel_buffer,
        format,
        memory_offset,
        memory_range };
    VkBufferView uniform_texel_buffer_view; // now to store the view
    resultb = vkCreateBufferView(logical_device, &uniform_texel_buffer_view_create_info, nullptr, &uniform_texel_buffer_view);
    if (resultb != VK_SUCCESS)
    {
        std::cout << "cant create buffer view\n";
        return false;
    }
    else
    {
        return true;
    }
    VkBufferViewCreateInfo storage_texel_buffer_view_create_info = {
        VK_STRUCTURE_TYPE_BUFFER_VIEW_CREATE_INFO,
        nullptr,
        0,
        storage_texel_buffer,
        format,
        memory_offset,
        memory_range };
    VkBufferView storage_texel_buffer_view; // now to store the view
    resultb = vkCreateBufferView(logical_device, &storage_texel_buffer_view_create_info, nullptr, &storage_texel_buffer_view);
    if (resultb != VK_SUCCESS)
    {
        std::cout << "cant create buffer view\n";
        return false;
    }
    else
    {
        return true;
    }
    return true;
}