#pragma once

#include "Functions.hpp"
#include <cstdint>
#include <span>
#include <string_view>

namespace Xyty::Vulkan {
VkPushConstantRange ReadSpirvPushConstants(std::span<const std::uint32_t> code, std::string_view entryPoint = "main");
}
