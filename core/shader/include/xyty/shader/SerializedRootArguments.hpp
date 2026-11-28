#pragma once

#include <xyty/graphics/container/NativeBindings.hpp>
#include <xyty/graphics/container/RootSignature.hpp>

namespace Xyty::Shader {
std::vector<Graphics::Container::NativeRootBinding> BuildSerializedComputeRoots(std::span<const Graphics::Container::NativeResourceBinding> resources, const Graphics::Container::RootSignatureLayout& layout);
std::vector<Graphics::Container::NativeRootBinding> BuildSerializedStageRoots(std::span<const Graphics::Container::NativeResourceBinding> resources, const Graphics::Container::RootSignatureLayout& layout, std::uint32_t visibility);
}
