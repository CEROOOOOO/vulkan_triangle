#pragma once
#include <Windows.h>
#include <iostream>
#include "VulkanFunctions.h"
bool creatingshadermodule();
bool specifyingpipelineshaderstages();
bool vertexbinding();
bool pipelineinputassemblystate();
bool pipelineviewport();
bool specifyingpipelinerasterization();
bool pipelinemultisamplestate();
bool pipelineblendstate();
bool creatingpipeline();
extern VkPipeline pipe;