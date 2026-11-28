#pragma once

#include <cstdint>
#include <vector>

namespace Xyty::Shader {
bool RemoveDeadSubgroupOperations(std::vector<std::uint32_t>& code, std::uint32_t vulkanVersion);
}
