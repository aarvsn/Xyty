#pragma once

#include <xyty/shader/GraphicsCompiler.hpp>
#include <xyty/shader/NativeArguments.hpp>
#include <xyty/shader/NativeLinkage.hpp>
#include <xyty/shader/ShaderArtifactBuilder.hpp>
#include <xyty/graphics/container/Native.hpp>
#include <Recompiler.hpp>

namespace Xyty::Shader::NativeGraphics {
std::uint32_t UserRegisterCount(const Graphics::Container::NativeBindings& bindings);
GraphicsArtifact CompileVertex(std::span<const std::byte> program, const Graphics::Container::RootSignatureLayout& root, const GraphicsArtifactKey& key, const ShaderRecompiler::SpirvTargetOptions& target);
GraphicsArtifact CompilePixel(std::span<const std::byte> program, const Graphics::Container::NativeVertexOutputs& vertex, const Graphics::Container::RootSignatureLayout& root, const GraphicsShaderLayout& layout, const GraphicsArtifactKey& key, const ShaderRecompiler::SpirvTargetOptions& target);
}
