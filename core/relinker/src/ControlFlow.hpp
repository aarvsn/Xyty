#pragma once

#include <xyty/relinker/Decoder.hpp>
#include <xyty/relinker/Image.hpp>

namespace Xyty::Relinker {
bool FollowTransfer(const Image& image, const DecodedInstruction& instruction, std::uint32_t address, const std::unordered_set<std::uint32_t>& imports, std::vector<std::uint32_t>& entries);
}
