#pragma once

namespace ShaderRecompiler { class IrProgram; struct ShaderComputeInputInfo; }

namespace Xyty::Shader::Dxil {
void MaskComputePadding(ShaderRecompiler::IrProgram& program, const ShaderRecompiler::ShaderComputeInputInfo& input);
}
