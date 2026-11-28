#pragma once

#include <IntermediateRepresentation/IrProgram.hpp>

namespace Xyty::Shader {
void OptimizeNativeProgram(ShaderRecompiler::IrProgram& program, std::uint32_t waveSize);
}
