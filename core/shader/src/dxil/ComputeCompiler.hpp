#pragma once

#include <xyty/shader/ComputeCompiler.hpp>

namespace Xyty::Shader::Dxil {
using Xyty::Shader::ComputeCompilation;
ComputeCompilation CompileCompute(ShaderRecompiler::IrProgram& program, const ShaderRecompiler::ShaderComputeInputInfo& input, const ShaderRecompiler::SpirvTargetOptions& target, const ShaderRecompiler::BindingLayout& layout);
}
