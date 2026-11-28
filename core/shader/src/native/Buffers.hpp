#pragma once

#include <IntermediateRepresentation/IrProgram.hpp>

namespace Xyty::Shader {
void MarkNativeBufferDescriptors(ShaderRecompiler::IrProgram& program);
void PrepareNativeAddressLoads(ShaderRecompiler::IrProgram& program);
}
