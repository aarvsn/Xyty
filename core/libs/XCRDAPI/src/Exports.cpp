#include <XCRDAPI.hpp>
#include "factory/Factory.hpp"

std::int32_t DStorageGetFactory(const Xyty::Guid& interfaceId, void** factory) noexcept(false) {
    return Xyty::Storage::GetFactory().QueryInterface(interfaceId, factory);
}
