#pragma once

#include <xyty/shader/runtime/ComputePipeline.hpp>

namespace Xyty::Shader::Runtime {
std::vector<VkDescriptorSetLayoutBinding> BuildComputeResourceLayout(const Vulkan::Context& context, std::span<const ArtifactDescriptor> descriptors);
}
