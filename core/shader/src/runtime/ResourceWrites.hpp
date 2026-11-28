#pragma once

#include <xyty/shader/runtime/ComputeResourceSet.hpp>

namespace Xyty::Shader::Runtime {
std::vector<VkWriteDescriptorSet> BuildComputeResourceWrites(const ComputePipeline& pipeline, std::span<const ComputeBufferDescriptors> buffers, std::span<const ComputeImageDescriptors> images);
}
