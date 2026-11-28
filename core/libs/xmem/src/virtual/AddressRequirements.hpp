#ifndef XYTY_XMEM_ADDRESS_REQUIREMENTS_HPP
#define XYTY_XMEM_ADDRESS_REQUIREMENTS_HPP

#include <xyty/platform/Windows.hpp>

#include <cstdint>

namespace Xyty::XMem {

MEM_ADDRESS_REQUIREMENTS GetAddressRequirements(std::uint32_t allocationType, std::uint64_t attributes);

}

#endif
