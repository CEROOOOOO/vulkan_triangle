#define VK_USE_PLATFORM_WIN32_KHR
#define VK_NO_PROTOTYPES
#include <iostream>
#include <vector>
#include <string>
#include "descriptors.h"
#include "device.h"
#include "buffer.h"
#include "imagebuffer.h"
VkResult resultds = VK_SUCCESS;
// DESCRIPTORS SET IDK WTF IS THIS
bool creatingsampler()
{ // how your image data is loaded inside shaders not related for descriptor case shaders dont understand a thing so we are supposed to specify everything which will be uploaded to shaders
    using namespace VulkanCookbook;
    VkFilter magFilter = VK_FILTER_LINEAR;
    VkFilter minFilter = VK_FILTER_LINEAR;
    VkSamplerMipmapMode mipmapmode = VK_SAMPLER_MIPMAP_MODE_NEAREST;
    VkSamplerAddressMode addressModeU = VK_SAMPLER_ADDRESS_MODE_REPEAT;
    VkSamplerAddressMode addressModeV = VK_SAMPLER_ADDRESS_MODE_MIRRORED_REPEAT;
    VkSamplerAddressMode addressModeW = VK_SAMPLER_ADDRESS_MODE_MIRROR_CLAMP_TO_EDGE;
    VkCompareOp compare_enable = VK_COMPARE_OP_LESS;
    VkCompareOp compare_operator = VK_COMPARE_OP_LESS;
    int mipLoadBias = 0;
    int maxAnisotropy = 0;
    int minLod = 0;
    int maxLod = 0;
    VkBorderColor border_colour = VK_BORDER_COLOR_FLOAT_TRANSPARENT_BLACK;
    VkSamplerCreateInfo sampler_create_info = {
        VK_STRUCTURE_TYPE_SAMPLER_CREATE_INFO,
        nullptr,
        0,
        magFilter,
        minFilter,
        mipmapmode,
        addressModeU,
        addressModeV,
        addressModeW,
        mipLoadBias,
        true,
        maxAnisotropy,
        compare_enable,
        compare_operator,
        minLod,
        maxLod,
        border_colour,
        false

    };
    VkSampler sampler;
    resultds = vkCreateSampler(logical_device, &sampler_create_info, nullptr, &sampler); // data gets stored in sampkler
    if (VK_SUCCESS != resultds)
    {
        std::cout << "Could not create a sampller";
        return false;
    }
    return true;
}
bool creatingsampledimage()
{ // these are the individual images through which shader reads same snalogy as creating a pool then using coomand buffers
    using namespace VulkanCookbook;
    VkFormatProperties format_properties;
    vkGetPhysicalDeviceFormatProperties(physical_device, format, &format_properties);
    if ((format_properties.optimalTilingFeatures & VK_FORMAT_FEATURE_SAMPLED_IMAGE_BIT) == 0)
    { // means in this case they have complete and are completet different means not set
        std::cout << "properties is not supported for a sampled image\n";
        return false;
    }
    if ((format_properties.optimalTilingFeatures & VK_FORMAT_FEATURE_SAMPLED_IMAGE_FILTER_LINEAR_BIT) == 0)
    {
        std::cout << "provided format is not supportesd for linear\n";
        return false;
    }
    if ((format_properties.optimalTilingFeatures & VK_FORMAT_FEATURE_STORAGE_IMAGE_BIT) == 0)
    {
        std::cout << "provided feature no supported\n";
        return false;
    }
    if ((format_properties.optimalTilingFeatures & VK_FORMAT_FEATURE_STORAGE_IMAGE_ATOMIC_BIT) == 0)
    {
        std::cout << "provided feature not supported\n";
        return false;
    }
    if ((format_properties.bufferFeatures & VK_FORMAT_FEATURE_UNIFORM_TEXEL_BUFFER_BIT) == 0)
    {
        std::cout << "provided feature is not supported in uniform texel\n";
        return false; // if not supported create a whoke buffer
    }
    if ((format_properties.bufferFeatures & VK_FORMAT_FEATURE_STORAGE_TEXEL_BUFFER_BIT) == 0)
    {
        std::cout << "provided feature is not supported in uniform texel\n";
        return false; // if not supported create a whoke buffer
    }
    if ((format_properties.bufferFeatures & VK_FORMAT_FEATURE_STORAGE_TEXEL_BUFFER_ATOMIC_BIT) == 0)
    {
        std::cout << "provided feature is not supported in uniform texel\n";
        return false; // if not supported create a whoke buffer
    }
    if ((format_properties.optimalTilingFeatures & VK_FORMAT_FEATURE_COLOR_ATTACHMENT_BIT) == 0)
    {
        std::cout << "provided feature is not supported in uniform texel\n";
        return false; // if not supported create a whoke buffer
    }
    if (aspect & (VK_IMAGE_ASPECT_DEPTH_BIT | VK_IMAGE_ASPECT_DEPTH_BIT) && (format_properties.optimalTilingFeatures & VK_FORMAT_FEATURE_DEPTH_STENCIL_ATTACHMENT_BIT) == 0)
    {
        std::cout << "Provoided attachment not suppoorted for an input attchemment \n";
        return false;
    }

    return true;
}
bool descriptorsetlayout()
{ // interface between ou application and shaders i guess
    using namespace VulkanCookbook;
    std::vector<VkDescriptorSetLayoutBinding> bindings; // for each resiource you want to create and assign send that to this
    VkDescriptorSetLayoutCreateInfo descriptor_set_layout_create_info = {
        VK_STRUCTURE_TYPE_DESCRIPTOR_SET_LAYOUT_CREATE_INFO,
        nullptr,
        0,
        static_cast<uint32_t>(bindings.size()),
        bindings.data()

    };
    VkDescriptorSetLayout descriptor_set_layout;
    resultds = vkCreateDescriptorSetLayout(logical_device, &descriptor_set_layout_create_info, nullptr, &descriptor_set_layout);
    if (VK_SUCCESS != resultds)
    {
        std::cout << "could nto create a layout for descriptor sets\n";
        return false;
    }
        
    return true;
}
bool descriptorpool()
{ // pool like it will contains different descriptor set
    // acc to book like allocating we have to do it from here
    using namespace VulkanCookbook;
    uint32_t maxSets = 0;
    std::vector<VkDescriptorPoolSize> descriptor_types; // like the descriptor which will be allocated from this pool
    VkDescriptorPoolCreateInfo descriptor_pool_create_info =
    {
        VK_STRUCTURE_TYPE_DESCRIPTOR_POOL_CREATE_INFO,
        nullptr,
        0,
        maxSets,
        static_cast<uint32_t>(descriptor_types.size()),
        descriptor_types.data() };
    VkDescriptorPool descriptor_pool;
    resultds = vkCreateDescriptorPool(logical_device, &descriptor_pool_create_info, nullptr, &descriptor_pool);
    if (resultds != VK_SUCCESS)
    {
        std::cout << "errort";
        return false;
    }
    /////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
    //-----------------------------------------------------------------------------ALLOCATING DESCRIPTOR SETS-------------------------------------------------------------------------------------
    std::vector<VkDescriptorSetLayout> descriptor_set_layouts; // like idk but ig like above i created only one here i am creating multiple
    VkDescriptorSetAllocateInfo descriptor_set_allocate_info =
    {
        VK_STRUCTURE_TYPE_DESCRIPTOR_SET_ALLOCATE_INFO,
        nullptr,
        descriptor_pool,
        static_cast<uint32_t>(descriptor_set_layouts.size()),
        descriptor_set_layouts.data() // i can use [0] but my book is saying so will just follow it later lessee----------------------------------------------------
    };
    std::vector<VkDescriptorSet> descriptor_sets;
    descriptor_sets.resize(descriptor_set_layouts.size());
    resultds = vkAllocateDescriptorSets(logical_device, &descriptor_set_allocate_info, descriptor_sets.data());
    if (resultds != VK_SUCCESS)

    {
        std::cout << "could not allocate descriptor sets \n";
        return false;
    }

    return true; // desriptor set layout is just structure actual data is provided by funvction -- and we update and bbind then only will not magically
}
// descriptor sets gather the resources from us and send it to shaders ig
bool updatingdescriptorsets()
{
    using namespace VulkanCookbook;
    struct ImageDescriptorInfo
    {
        VkDescriptorSet TargetDescriptorSet;
        uint32_t TargetDescriptorBinding;
        uint32_t TargetArrayElement;
        VkDescriptorType TargetDescriptorType;
        std::vector<VkDescriptorImageInfo> ImageInfos;
    };
    struct BufferDescriptorInfo
    {
        VkDescriptorSet TargetDescriptorSet;
        uint32_t TargetDescriptorBinding;
        uint32_t TargetArrayElement;
        VkDescriptorType TargetDescriptorType;
        std::vector<VkDescriptorBufferInfo> BufferInfos;
    };
    struct TexelBufferDescriptorInfo
    {
        VkDescriptorSet TargetDescriptorSet;
        uint32_t TargetDescriptorBinding;
        uint32_t TargetArrayElement;
        VkDescriptorType TargetDescriptorType;
        std::vector<VkBufferView> TexelBufferViews;
    };
    struct CopyDescriptorInfo
    {
        VkDescriptorSet TargetDescriptorSet;
        uint32_t TargetDescriptorBinding;
        uint32_t TargetArrayElement;
        VkDescriptorSet SourceDescriptorSet;
        uint32_t SourceDescriptorBinding;
        uint32_t SourceArrayElement;
        uint32_t DescriptorCount;
    };
    std::vector<ImageDescriptorInfo> image_descriptor_infos;
    std::vector<BufferDescriptorInfo> buffer_descriptor_infos;
    std::vector<TexelBufferDescriptorInfo> texel_buffer_descriptor_infos;
    std::vector<CopyDescriptorInfo> copy_descriptor_infos;
    std::vector<VkCopyDescriptorSet> copy_descriptors;
    std::vector<VkWriteDescriptorSet> write_descriptors;
    for (auto& image_descriptor : image_descriptor_infos)
    {
        write_descriptors.push_back({ VK_STRUCTURE_TYPE_WRITE_DESCRIPTOR_SET,
                                     nullptr,
                                     image_descriptor.TargetDescriptorSet,
                                     image_descriptor.TargetDescriptorBinding,
                                     image_descriptor.TargetArrayElement,
                                     static_cast<uint32_t>(image_descriptor.ImageInfos.size()),
                                     image_descriptor.TargetDescriptorType,
                                     image_descriptor.ImageInfos.data(),
                                     nullptr,
                                     nullptr });
    }
    for (auto& buffer_descriptor : buffer_descriptor_infos)
    {
        write_descriptors.push_back({ VK_STRUCTURE_TYPE_WRITE_DESCRIPTOR_SET,
                                     nullptr,
                                     buffer_descriptor.TargetDescriptorSet,
                                     buffer_descriptor.TargetDescriptorBinding,
                                     buffer_descriptor.TargetArrayElement,
                                     static_cast<uint32_t>(buffer_descriptor.BufferInfos.size()),
                                     buffer_descriptor.TargetDescriptorType,
                                     nullptr,
                                     buffer_descriptor.BufferInfos.data(),
                                     nullptr });
    }
    for (auto& texel_buffer_descriptor : texel_buffer_descriptor_infos)
    {
        write_descriptors.push_back({
            VK_STRUCTURE_TYPE_WRITE_DESCRIPTOR_SET,
            nullptr,
            texel_buffer_descriptor.TargetDescriptorSet,
            texel_buffer_descriptor.TargetDescriptorBinding,
            texel_buffer_descriptor.TargetArrayElement,
            static_cast<uint32_t>(texel_buffer_descriptor.TexelBufferViews.size()),
            texel_buffer_descriptor.TargetDescriptorType,
            nullptr,
            nullptr,
            texel_buffer_descriptor.TexelBufferViews.data(),
            });
    }
    for (auto& copy_descriptor : copy_descriptor_infos)
    {
        copy_descriptors.push_back({ VK_STRUCTURE_TYPE_COPY_DESCRIPTOR_SET,
                                    nullptr,
                                    copy_descriptor.SourceDescriptorSet,
                                    copy_descriptor.SourceDescriptorBinding,
                                    copy_descriptor.SourceArrayElement,
                                    copy_descriptor.TargetDescriptorSet,
                                    copy_descriptor.TargetDescriptorBinding,
                                    copy_descriptor.TargetArrayElement,
                                    copy_descriptor.DescriptorCount });
    }
    vkUpdateDescriptorSets(logical_device, static_cast<uint32_t>(write_descriptors.size()), write_descriptors.data(), static_cast<uint32_t>(copy_descriptors.size()), copy_descriptors.data());
    return true;
}