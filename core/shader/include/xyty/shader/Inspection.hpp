#pragma once

#include <cstddef>
#include <span>
#include <string>

namespace Xyty::Shader {
std::string InspectDxil(std::span<const std::byte> code);
}
