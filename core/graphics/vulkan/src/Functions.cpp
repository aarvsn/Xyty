#include <xyty/vulkan/Context.hpp>

void Xyty::Vulkan::Context::loadInstanceFunctions() {
    instanceFunctions.destroyInstance = RequireFunction<PFN_vkDestroyInstance>(getInstanceProcAddr(instance, "vkDestroyInstance"), "vkDestroyInstance");
    instanceFunctions.enumeratePhysicalDevices = RequireFunction<PFN_vkEnumeratePhysicalDevices>(getInstanceProcAddr(instance, "vkEnumeratePhysicalDevices"), "vkEnumeratePhysicalDevices");
    instanceFunctions.getPhysicalDeviceProperties = RequireFunction<PFN_vkGetPhysicalDeviceProperties2>(getInstanceProcAddr(instance, "vkGetPhysicalDeviceProperties2"), "vkGetPhysicalDeviceProperties2");
    instanceFunctions.getMemoryProperties = RequireFunction<PFN_vkGetPhysicalDeviceMemoryProperties>(getInstanceProcAddr(instance, "vkGetPhysicalDeviceMemoryProperties"), "vkGetPhysicalDeviceMemoryProperties");
    instanceFunctions.getQueueFamilies = RequireFunction<PFN_vkGetPhysicalDeviceQueueFamilyProperties>(getInstanceProcAddr(instance, "vkGetPhysicalDeviceQueueFamilyProperties"), "vkGetPhysicalDeviceQueueFamilyProperties");
    instanceFunctions.getFeatures = RequireFunction<PFN_vkGetPhysicalDeviceFeatures2>(getInstanceProcAddr(instance, "vkGetPhysicalDeviceFeatures2"), "vkGetPhysicalDeviceFeatures2");
    instanceFunctions.enumerateExtensions = RequireFunction<PFN_vkEnumerateDeviceExtensionProperties>(getInstanceProcAddr(instance, "vkEnumerateDeviceExtensionProperties"), "vkEnumerateDeviceExtensionProperties");
    instanceFunctions.createDevice = RequireFunction<PFN_vkCreateDevice>(getInstanceProcAddr(instance, "vkCreateDevice"), "vkCreateDevice");
    instanceFunctions.getDeviceProcAddr = RequireFunction<PFN_vkGetDeviceProcAddr>(getInstanceProcAddr(instance, "vkGetDeviceProcAddr"), "vkGetDeviceProcAddr");
    instanceFunctions.getExternalBufferProperties = RequireFunction<PFN_vkGetPhysicalDeviceExternalBufferProperties>(getInstanceProcAddr(instance, "vkGetPhysicalDeviceExternalBufferProperties"), "vkGetPhysicalDeviceExternalBufferProperties");
    instanceFunctions.getExternalSemaphoreProperties = RequireFunction<PFN_vkGetPhysicalDeviceExternalSemaphoreProperties>(getInstanceProcAddr(instance, "vkGetPhysicalDeviceExternalSemaphoreProperties"), "vkGetPhysicalDeviceExternalSemaphoreProperties");
    instanceFunctions.getImageFormatProperties = RequireFunction<PFN_vkGetPhysicalDeviceImageFormatProperties2>(getInstanceProcAddr(instance, "vkGetPhysicalDeviceImageFormatProperties2"), "vkGetPhysicalDeviceImageFormatProperties2");
}

void Xyty::Vulkan::Context::loadDeviceFunctions() {
#define XYTY_VULKAN_FUNCTION(field, name) deviceFunctions.field = RequireFunction<PFN_##name>(instanceFunctions.getDeviceProcAddr(device, #name), #name)
    XYTY_VULKAN_FUNCTION(destroyDevice, vkDestroyDevice);
    XYTY_VULKAN_FUNCTION(getDeviceQueue, vkGetDeviceQueue);
    XYTY_VULKAN_FUNCTION(createBuffer, vkCreateBuffer);
    XYTY_VULKAN_FUNCTION(destroyBuffer, vkDestroyBuffer);
    XYTY_VULKAN_FUNCTION(getBufferRequirements, vkGetBufferMemoryRequirements2);
    XYTY_VULKAN_FUNCTION(allocateMemory, vkAllocateMemory);
    XYTY_VULKAN_FUNCTION(freeMemory, vkFreeMemory);
    XYTY_VULKAN_FUNCTION(bindBufferMemory, vkBindBufferMemory);
    XYTY_VULKAN_FUNCTION(getHostPointerProperties, vkGetMemoryHostPointerPropertiesEXT);
    XYTY_VULKAN_FUNCTION(getBufferAddress, vkGetBufferDeviceAddress);
    XYTY_VULKAN_FUNCTION(mapMemory, vkMapMemory);
    XYTY_VULKAN_FUNCTION(unmapMemory, vkUnmapMemory);
    XYTY_VULKAN_FUNCTION(createCommandPool, vkCreateCommandPool);
    XYTY_VULKAN_FUNCTION(destroyCommandPool, vkDestroyCommandPool);
    XYTY_VULKAN_FUNCTION(resetCommandPool, vkResetCommandPool);
    XYTY_VULKAN_FUNCTION(allocateCommandBuffers, vkAllocateCommandBuffers);
    XYTY_VULKAN_FUNCTION(beginCommandBuffer, vkBeginCommandBuffer);
    XYTY_VULKAN_FUNCTION(endCommandBuffer, vkEndCommandBuffer);
    XYTY_VULKAN_FUNCTION(pipelineBarrier, vkCmdPipelineBarrier);
    XYTY_VULKAN_FUNCTION(copyBuffer, vkCmdCopyBuffer);
    XYTY_VULKAN_FUNCTION(fillBuffer, vkCmdFillBuffer);
    XYTY_VULKAN_FUNCTION(createFence, vkCreateFence);
    XYTY_VULKAN_FUNCTION(destroyFence, vkDestroyFence);
    XYTY_VULKAN_FUNCTION(queueSubmit, vkQueueSubmit);
    XYTY_VULKAN_FUNCTION(waitForFences, vkWaitForFences);
    XYTY_VULKAN_FUNCTION(queueWaitIdle, vkQueueWaitIdle);
    XYTY_VULKAN_FUNCTION(createShaderModule, vkCreateShaderModule);
    XYTY_VULKAN_FUNCTION(destroyShaderModule, vkDestroyShaderModule);
    XYTY_VULKAN_FUNCTION(createPipelineLayout, vkCreatePipelineLayout);
    XYTY_VULKAN_FUNCTION(destroyPipelineLayout, vkDestroyPipelineLayout);
    XYTY_VULKAN_FUNCTION(createComputePipelines, vkCreateComputePipelines);
    XYTY_VULKAN_FUNCTION(createGraphicsPipelines, vkCreateGraphicsPipelines);
    XYTY_VULKAN_FUNCTION(createRenderPass, vkCreateRenderPass);
    XYTY_VULKAN_FUNCTION(destroyRenderPass, vkDestroyRenderPass);
    XYTY_VULKAN_FUNCTION(createFramebuffer, vkCreateFramebuffer);
    XYTY_VULKAN_FUNCTION(destroyFramebuffer, vkDestroyFramebuffer);
    XYTY_VULKAN_FUNCTION(beginRenderPass, vkCmdBeginRenderPass);
    XYTY_VULKAN_FUNCTION(endRenderPass, vkCmdEndRenderPass);
    XYTY_VULKAN_FUNCTION(draw, vkCmdDraw);
    XYTY_VULKAN_FUNCTION(destroyPipeline, vkDestroyPipeline);
    XYTY_VULKAN_FUNCTION(bindPipeline, vkCmdBindPipeline);
    XYTY_VULKAN_FUNCTION(pushConstants, vkCmdPushConstants);
    XYTY_VULKAN_FUNCTION(dispatch, vkCmdDispatch);
    XYTY_VULKAN_FUNCTION(createSemaphore, vkCreateSemaphore);
    XYTY_VULKAN_FUNCTION(destroySemaphore, vkDestroySemaphore);
    XYTY_VULKAN_FUNCTION(importSemaphore, vkImportSemaphoreWin32HandleKHR);
    XYTY_VULKAN_FUNCTION(getSemaphoreValue, vkGetSemaphoreCounterValue);
    XYTY_VULKAN_FUNCTION(waitSemaphores, vkWaitSemaphores);
    XYTY_VULKAN_FUNCTION(createImage, vkCreateImage);
    XYTY_VULKAN_FUNCTION(destroyImage, vkDestroyImage);
    XYTY_VULKAN_FUNCTION(getImageRequirements, vkGetImageMemoryRequirements2);
    XYTY_VULKAN_FUNCTION(bindImageMemory, vkBindImageMemory);
    XYTY_VULKAN_FUNCTION(clearColorImage, vkCmdClearColorImage);
    XYTY_VULKAN_FUNCTION(copyImageToBuffer, vkCmdCopyImageToBuffer);
    XYTY_VULKAN_FUNCTION(createImageView, vkCreateImageView);
    XYTY_VULKAN_FUNCTION(destroyImageView, vkDestroyImageView);
    XYTY_VULKAN_FUNCTION(createSampler, vkCreateSampler);
    XYTY_VULKAN_FUNCTION(destroySampler, vkDestroySampler);
    XYTY_VULKAN_FUNCTION(createDescriptorSetLayout, vkCreateDescriptorSetLayout);
    XYTY_VULKAN_FUNCTION(destroyDescriptorSetLayout, vkDestroyDescriptorSetLayout);
    XYTY_VULKAN_FUNCTION(createDescriptorPool, vkCreateDescriptorPool);
    XYTY_VULKAN_FUNCTION(destroyDescriptorPool, vkDestroyDescriptorPool);
    XYTY_VULKAN_FUNCTION(allocateDescriptorSets, vkAllocateDescriptorSets);
    XYTY_VULKAN_FUNCTION(updateDescriptorSets, vkUpdateDescriptorSets);
    XYTY_VULKAN_FUNCTION(bindDescriptorSets, vkCmdBindDescriptorSets);
#undef XYTY_VULKAN_FUNCTION
}
