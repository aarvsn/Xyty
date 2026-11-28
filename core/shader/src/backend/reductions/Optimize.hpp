#pragma once

#include <xyty/shader/ComputeCompiler.hpp>

namespace Xyty::Shader {
bool OptimizeWaveReductions(std::vector<std::uint32_t>& code, const ShaderRecompiler::ShaderComputeInputInfo& input, const ShaderRecompiler::SpirvTargetOptions& target);
}
