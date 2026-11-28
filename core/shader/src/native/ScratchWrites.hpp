#pragma once

#include <RdnaDecoder/RdnaProgram.hpp>
#include <optional>

namespace Xyty::Shader {
std::optional<ShaderRecompiler::RdnaProgram> RemoveUnusedScratchWrites(const ShaderRecompiler::RdnaProgram& program);
}
