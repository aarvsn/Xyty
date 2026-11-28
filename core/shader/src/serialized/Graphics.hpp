#pragma once

#include <xyty/shader/SerializedGraphicsCompiler.hpp>
#include <xyty/graphics/container/SerializedStage.hpp>
#include <xyty/graphics/container/SerializedGraphicsShader.hpp>

namespace Xyty::Shader::SerializedGraphics {
SerializedGraphicsStageCompilation Finish(ShaderRecompiler::IrProgram& program, StageCompilation compiled, const Graphics::Container::SerializedStageMetadata& metadata, const Graphics::Container::RootSignatureLayout& root, std::uint32_t visibility);
}
