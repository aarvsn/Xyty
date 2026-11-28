#ifndef XYTY_XMEM_VIRTUAL_VALIDATION_HPP
#define XYTY_XMEM_VIRTUAL_VALIDATION_HPP

#include <cstdint>

namespace Xyty::XMem {

void ValidateVirtualAllocation(std::uint32_t allocationType, std::uint64_t attributes, std::uint32_t protection);

}

#endif
