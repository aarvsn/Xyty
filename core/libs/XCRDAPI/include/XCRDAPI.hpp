#ifndef XYTY_XCRDAPI_HPP
#define XYTY_XCRDAPI_HPP

#include <xyty/Types.hpp>

#include <cstdint>

extern "C" {

std::int32_t DStorageGetFactory(const Xyty::Guid& interfaceId, void** factory) noexcept(false);

}

#endif
