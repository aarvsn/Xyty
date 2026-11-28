#pragma once

#include <xyty/graphics/container/NativeBindings.hpp>
#include <xyty/graphics/container/RootSignature.hpp>
#include <optional>
#include <xyty/shader/NativeRootArgumentWriter.hpp>

namespace Xyty::Shader {
void ValidateNativeRootLayout(const Graphics::Container::RootSignatureLayout& layout, std::uint32_t visibility);
void ValidateNativeRootBinding(const Graphics::Container::RootSignatureLayout& layout, const Graphics::Container::NativeRootBinding& binding, std::optional<Graphics::Container::RootRangeKind> rangeKind = std::nullopt, NativeRootBindingMode mode = NativeRootBindingMode::LogicalRegisters, std::uint32_t visibility = 0);
}
