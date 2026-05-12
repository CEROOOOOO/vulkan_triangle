#define VK_USE_PLATFORM_WIN32_KHR
#define VK_NO_PROTOTYPES
#include <iostream>
#include <vector>
#include <string>
#include "cmdbuffer.h"
#include "device.h"
#include "present.h"
#include "buffer.h"
#include "imagebuffer.h"
#include "renderpass.h"
#include "pipeline.h"
#include <fstream>
VkShaderModule vertex_shader_module;
VkShaderModule fragment_shader_module;
VkResult resultpipe;
std::vector <VkPipelineShaderStageCreateInfo>shader_stage_create_infos = {};
VkPipelineVertexInputStateCreateInfo vertex_input_state_create_info = {};
VkPipelineInputAssemblyStateCreateInfo input_assembly_state_create_info = {};
VkPipelineViewportStateCreateInfo viewport_state_create_info = {};
VkPipelineRasterizationStateCreateInfo rasterization_state_create_info = {};
VkPipelineMultisampleStateCreateInfo multisample_state_create_info = {};
VkPipelineColorBlendStateCreateInfo color_blend_state_create_info = {};
VkPipeline pipe;
VkPipelineLayout pipe_layout;
std::vector <VkVertexInputBindingDescription> binding_descriptions;
std::vector<VkVertexInputAttributeDescription> attribute_descriptions;
VkViewport viewports{};
VkRect2D scissor{};
VkPipelineColorBlendAttachmentState
color_blend_attach;
std::vector<unsigned char> readSPIRV(const std::string& filename) {
	std::ifstream file(filename, std::ios::binary | std::ios::ate);
	if (!file.is_open()) {
		std::cout << "failed to open shader file: " << filename << "\n";
		return {};
	}
	size_t filesize = (size_t)file.tellg();
	std::vector<unsigned char> buffer(filesize);
	file.seekg(0);
	file.read(reinterpret_cast<char*>(buffer.data()), filesize);
	return buffer;
}
bool creatingshadermodule()//like this is the storage of shader means spirv is stored here and from here we can send it to pipeline 
{
	using namespace VulkanCookbook;
	std::vector <unsigned char> vertex_source_code = readSPIRV("vertx2.spv");
	VkShaderModuleCreateInfo vertex_shader_module_create_info = {};
	vertex_shader_module_create_info.sType = VK_STRUCTURE_TYPE_SHADER_MODULE_CREATE_INFO;
	vertex_shader_module_create_info.pNext = nullptr;
	vertex_shader_module_create_info.flags = 0;
	vertex_shader_module_create_info.codeSize = vertex_source_code.size();
	vertex_shader_module_create_info.pCode = reinterpret_cast<uint32_t const*>(vertex_source_code.data());
	resultpipe = vkCreateShaderModule(logical_device, &vertex_shader_module_create_info, nullptr, &vertex_shader_module);
	if (VK_SUCCESS != resultpipe)
	{
	std:: cout << "couldnt create shader module " << "\n";
	return false;
	}
	std::vector <unsigned char> fragment_source_code = readSPIRV("frag.spv");
	VkShaderModuleCreateInfo fragment_shader_module_create_info = {};
	fragment_shader_module_create_info.sType = VK_STRUCTURE_TYPE_SHADER_MODULE_CREATE_INFO;
	fragment_shader_module_create_info.pNext = nullptr;
	fragment_shader_module_create_info.flags = 0;
	fragment_shader_module_create_info.codeSize = fragment_source_code.size();
	fragment_shader_module_create_info.pCode = reinterpret_cast<uint32_t const*>(fragment_source_code.data());
	resultpipe = vkCreateShaderModule(logical_device, &fragment_shader_module_create_info, nullptr, &fragment_shader_module);
	if (VK_SUCCESS != resultpipe)
	{
		std::cout << "couldnt create shader module2 " << "\n";
		return false;
	}
	return true;

}
bool specifyingpipelineshaderstages()//like in graphics shaders there are many shaders like vert frag blah blah so this to specify 
{
	using namespace VulkanCookbook;
	struct ShaderStageParameters {
		VkShaderStageFlagBits shaderstage;
		VkShaderModule shadermodule;
		char const* entrypointname;
		VkSpecializationInfo const* specializationinfo;
	};
	std::vector<ShaderStageParameters>shader_stage_params = {
		{
			VK_SHADER_STAGE_VERTEX_BIT,
			vertex_shader_module,
			"main",
			nullptr

		},
		{
			VK_SHADER_STAGE_FRAGMENT_BIT,
			fragment_shader_module,
			"main",
			nullptr
		}
	};
	shader_stage_create_infos.clear();
	for (auto& shader_stage : shader_stage_params) {
		shader_stage_create_infos.push_back({
			VK_STRUCTURE_TYPE_PIPELINE_SHADER_STAGE_CREATE_INFO,
			nullptr,
			0,
			shader_stage.shaderstage,
			shader_stage.shadermodule,
			shader_stage.entrypointname,
			shader_stage.specializationinfo
			});
	}
	return true;
}
bool vertexbinding()//like to specify from where to take vertex data
{
	using namespace VulkanCookbook;
	binding_descriptions = {
	{
		0,
		3 * sizeof(float),   //  was 8, now 3
		VK_VERTEX_INPUT_RATE_VERTEX
	}
	};

	attribute_descriptions = {
		{
			0,    // location
			0,    // binding
			VK_FORMAT_R32G32B32_SFLOAT,
			0     // offset
		}
	};
	vertex_input_state_create_info.sType = VK_STRUCTURE_TYPE_PIPELINE_VERTEX_INPUT_STATE_CREATE_INFO;
	vertex_input_state_create_info.pNext = nullptr;
	vertex_input_state_create_info.flags = 0;
	vertex_input_state_create_info.vertexBindingDescriptionCount = binding_descriptions.size();
	vertex_input_state_create_info.pVertexBindingDescriptions = binding_descriptions.data();
	vertex_input_state_create_info.vertexAttributeDescriptionCount = attribute_descriptions.size();
	vertex_input_state_create_info.pVertexAttributeDescriptions = attribute_descriptions.data();
	return true;
}
bool pipelineinputassemblystate() {
	using namespace VulkanCookbook;
	input_assembly_state_create_info.sType = VK_STRUCTURE_TYPE_PIPELINE_INPUT_ASSEMBLY_STATE_CREATE_INFO;
	input_assembly_state_create_info.pNext = nullptr;
	input_assembly_state_create_info.flags = 0;
	input_assembly_state_create_info.topology = VK_PRIMITIVE_TOPOLOGY_TRIANGLE_LIST;
	input_assembly_state_create_info.primitiveRestartEnable = VK_FALSE;
	return true;
}
bool pipelineviewport() {
	using namespace VulkanCookbook;
	viewports.x = 0.0f;
	viewports.y = 0.0f;
	viewports.width = (float)size_of_images.width;
	viewports.height = (float)size_of_images.height;
	viewports.minDepth = 0.0f;
	viewports.maxDepth = 1.0f;

	scissor.offset = { 0, 0 };
	scissor.extent = surface_capabilities.currentExtent;

		viewport_state_create_info.sType = VK_STRUCTURE_TYPE_PIPELINE_VIEWPORT_STATE_CREATE_INFO; 
		viewport_state_create_info.pNext = nullptr;
		viewport_state_create_info.flags = 0;
		viewport_state_create_info.viewportCount = 1;
		viewport_state_create_info.pViewports = &viewports;
		viewport_state_create_info.scissorCount = 1;
		viewport_state_create_info.pScissors = &scissor;
		return true;

}
bool specifyingpipelinerasterization()//generates fragments
{
	using namespace VulkanCookbook;
	rasterization_state_create_info.sType = VK_STRUCTURE_TYPE_PIPELINE_RASTERIZATION_STATE_CREATE_INFO;
	rasterization_state_create_info.pNext = nullptr;
	rasterization_state_create_info.flags = 0;
	rasterization_state_create_info.depthClampEnable = VK_FALSE;
	rasterization_state_create_info.rasterizerDiscardEnable = false;
	rasterization_state_create_info.polygonMode = VK_POLYGON_MODE_FILL;
	rasterization_state_create_info.cullMode = VK_CULL_MODE_NONE;
	rasterization_state_create_info.frontFace = VK_FRONT_FACE_COUNTER_CLOCKWISE;
	rasterization_state_create_info.depthBiasEnable = VK_FALSE;
	rasterization_state_create_info.depthBiasConstantFactor = 0.0f;
	rasterization_state_create_info.depthBiasClamp = 0.0f;
	rasterization_state_create_info.depthBiasSlopeFactor = 0.0f;
	rasterization_state_create_info.lineWidth = 1.0f;
	return true;

}
bool pipelinemultisamplestate() {
	using namespace VulkanCookbook;
	multisample_state_create_info.sType = VK_STRUCTURE_TYPE_PIPELINE_MULTISAMPLE_STATE_CREATE_INFO;
	multisample_state_create_info.pNext = nullptr;
	multisample_state_create_info.flags = 0;
	multisample_state_create_info.rasterizationSamples = VK_SAMPLE_COUNT_1_BIT;
	multisample_state_create_info.sampleShadingEnable = false;
	multisample_state_create_info.minSampleShading = 1.0f;
	multisample_state_create_info.pSampleMask = nullptr;
	multisample_state_create_info.alphaToCoverageEnable = VK_FALSE;
	multisample_state_create_info.alphaToOneEnable = VK_FALSE;
	return true;
}
bool pipelineblendstate()
{
	using namespace VulkanCookbook;

	color_blend_attach
		.blendEnable = VK_FALSE;
	color_blend_attach
		.srcColorBlendFactor =
		VK_BLEND_FACTOR_ONE;
	color_blend_attach
		.dstColorBlendFactor =
		VK_BLEND_FACTOR_ZERO;
	color_blend_attach
		.colorBlendOp =
		VK_BLEND_OP_ADD;
	color_blend_attach
		.srcAlphaBlendFactor =
		VK_BLEND_FACTOR_ONE;
	color_blend_attach
		.dstAlphaBlendFactor =
		VK_BLEND_FACTOR_ZERO;
	color_blend_attach
		.alphaBlendOp =
		VK_BLEND_OP_ADD;
	color_blend_attach
		.colorWriteMask
		= VK_COLOR_COMPONENT_R_BIT
		| VK_COLOR_COMPONENT_G_BIT
		| VK_COLOR_COMPONENT_B_BIT
		| VK_COLOR_COMPONENT_A_BIT;
	printf("color blend attachment state filled.\n");
	color_blend_state_create_info.sType =
		VK_STRUCTURE_TYPE_PIPELINE_COLOR_BLEND_STATE_CREATE_INFO;
	color_blend_state_create_info.pNext = NULL;
	color_blend_state_create_info.flags = 0;
	color_blend_state_create_info
		.logicOpEnable = VK_FALSE;
	color_blend_state_create_info
		.logicOp = VK_LOGIC_OP_COPY;
	color_blend_state_create_info
		.attachmentCount = 1;
	color_blend_state_create_info
		.pAttachments =
		&color_blend_attach;
	for (uint32_t i = 0; i < 4; i++) {
		color_blend_state_create_info.
			blendConstants[i] = 0.0f;
	}
	printf("color blend state info filled.\n");
	return true;

}
bool creatingpipeline() {
	using namespace VulkanCookbook;  
	VkPipelineLayoutCreateInfo
		pipe_lay_cre_info;
	pipe_lay_cre_info.sType =
		VK_STRUCTURE_TYPE_PIPELINE_LAYOUT_CREATE_INFO;
	pipe_lay_cre_info.pNext = NULL;
	pipe_lay_cre_info.flags = 0;
	pipe_lay_cre_info.setLayoutCount = 0;
	pipe_lay_cre_info.pSetLayouts = NULL;
	pipe_lay_cre_info
		.pushConstantRangeCount = 0;
	pipe_lay_cre_info
		.pPushConstantRanges = NULL;

	resultpipe = vkCreatePipelineLayout(logical_device, &pipe_lay_cre_info, NULL, &pipe_layout);
	if(VK_SUCCESS != resultpipe)
	{
		std::cout << "error in pipeline layout \n";
		return false;
	}
	//
	//create pipeline
	//
	VkGraphicsPipelineCreateInfo
		pipe_cre_info {};
	pipe_cre_info.sType =
		VK_STRUCTURE_TYPE_GRAPHICS_PIPELINE_CREATE_INFO;
	pipe_cre_info.pNext = NULL;
	pipe_cre_info.flags = 0;
	pipe_cre_info.stageCount = static_cast<uint32_t>(shader_stage_create_infos.size());
	pipe_cre_info.pStages =
		shader_stage_create_infos.data();
	pipe_cre_info.pVertexInputState = 
		&vertex_input_state_create_info;
	pipe_cre_info.pInputAssemblyState =
		&input_assembly_state_create_info;
	pipe_cre_info.pTessellationState = NULL;
	pipe_cre_info.pViewportState =
		&viewport_state_create_info;
	pipe_cre_info.pRasterizationState =
		&rasterization_state_create_info;
	pipe_cre_info.pMultisampleState =
		&multisample_state_create_info;
	pipe_cre_info.pDepthStencilState = NULL;
	pipe_cre_info.pColorBlendState =
		&color_blend_state_create_info;
	pipe_cre_info.pDynamicState = NULL;

	pipe_cre_info.layout = pipe_layout;
	pipe_cre_info.renderPass = render_pass;
	pipe_cre_info.subpass = 0;
	pipe_cre_info.basePipelineHandle =
		VK_NULL_HANDLE;
	pipe_cre_info.basePipelineIndex = -1;


	resultpipe = vkCreateGraphicsPipelines(logical_device, VK_NULL_HANDLE, 1, &pipe_cre_info, NULL, &pipe);
	if (VK_SUCCESS != resultpipe)
	{
		std::cout << "error creating pipeline" << pipe << "\n";
		return false;
	}
	//
	return true;
}
