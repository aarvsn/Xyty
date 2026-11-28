#pragma once

#include <cstdint>
#include <cstddef>
#include <vector>

namespace Xyty::Shader {
std::size_t ReduceWaveOperations(std::vector<std::uint32_t>& code);
}
