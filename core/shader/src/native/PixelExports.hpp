#pragma once

#include <IntermediateRepresentation/IrProgram.hpp>

namespace Xyty::Shader {
void RemoveDisabledPixelExportSources(ShaderRecompiler::IrProgram& program);
}
