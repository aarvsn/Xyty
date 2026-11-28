#pragma once

#include <xyty/shader/Artifact.hpp>
#include <xyty/vulkan/Context.hpp>

namespace Xyty::Shader::Runtime {
void CheckRequirements(const Vulkan::Context& context, const ComputeArtifact& artifact);
std::array<std::uint32_t, 3> ReadComputeWorkgroup(const ComputeArtifact& artifact);
}
