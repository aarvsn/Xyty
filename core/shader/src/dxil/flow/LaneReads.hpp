#pragma once

namespace ShaderRecompiler { class IrProgram; struct ShaderComputeInputInfo; }

namespace Xyty::Shader::Dxil::Flow {
void ValidateLaneReads(const ShaderRecompiler::IrProgram& program, const ShaderRecompiler::ShaderComputeInputInfo& input);
}
