#include "Compilation.hpp"
#include <xyty/shader/runtime/ComputePipeline.hpp>
#include <iostream>

void Xyty::Shader::Tools::CheckArtifactGpu(const ComputeArtifact& artifact) {
    Vulkan::Context context(0);
    Runtime::ComputePipeline pipeline(context, artifact);
    std::cout << "gpu=" << context.GetProperties().deviceName << " pipeline=created\n";
}
