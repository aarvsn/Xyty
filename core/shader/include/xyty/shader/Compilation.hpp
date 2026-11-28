#pragma once

#include <SpirvBackend/SpirvEmitter.hpp>

namespace Xyty::Shader {
struct StageCompilation {
    std::vector<std::uint32_t> code;
    ShaderRecompiler::CompiledBindingLayout bindings;
    ShaderRecompiler::SpirvEmitInfo info;
};
}
