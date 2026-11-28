#pragma once

#include <xyty/vulkan/Buffer.hpp>

namespace Xyty::Vulkan::Tests {
void Copy(Context& context, const Buffer& source, const Buffer& destination, VkDeviceSize size);
void CheckCompute(Context& context, Buffer& imported, Buffer& scratch, bool repeated);
void CheckAddress(Context& context, VkDeviceAddress address, std::span<const std::byte> expected);
}
