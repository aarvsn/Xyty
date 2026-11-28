#pragma once

#include <xyty/shader/RootArguments.hpp>
#include <optional>

namespace Xyty::Shader::Dxil {
std::optional<RootArgumentRange> MatchRootArgument(const BufferBinding& binding, const Graphics::Container::RootParameter& parameter, std::uint32_t index, std::uint32_t visibility);
}
