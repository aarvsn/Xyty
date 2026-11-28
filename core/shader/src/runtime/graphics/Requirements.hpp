#pragma once

#include <xyty/shader/GraphicsArtifact.hpp>
#include <xyty/vulkan/Context.hpp>

namespace Xyty::Shader::Runtime {
void CheckGraphicsRequirements(const Vulkan::Context& context, const GraphicsArtifact& artifact);
}
