#pragma once

#include <xyty/graphics/container/NativeInterface.hpp>
#include <Optimization/ShaderStageInputInfo.hpp>

namespace Xyty::Shader {
void LinkNativePixelAttributes(ShaderRecompiler::ShaderPixelInputInfo& input, const Graphics::Container::NativePixelInputs& pixel, const Graphics::Container::NativeVertexOutputs& vertex);
}
