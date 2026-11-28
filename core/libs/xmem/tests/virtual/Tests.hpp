#ifndef XYTY_XMEM_VIRTUAL_TESTS_HPP
#define XYTY_XMEM_VIRTUAL_TESTS_HPP

#include "../heap/Tests.hpp"

#include <xyty/platform/WindowsError.hpp>

#include <exception>
#include <memory>

namespace Xyty::Tests {

struct ReleaseRegion {
    void operator()(void* address) const noexcept {
        if (!VirtualFree(address, 0, MEM_RELEASE)) std::terminate();
    }
};

using Region = std::unique_ptr<void, ReleaseRegion>;

inline Region AllocateRegion(std::size_t size, DWORD allocationType, DWORD protection) {
    auto* address = VirtualAlloc(nullptr, size, allocationType, protection);
    if (!address) Xyty::Windows::ThrowLastError("VirtualAlloc test allocation");
    return Region(address);
}

void CheckQuery();
void CheckVirtualAllocation();
void CheckAddressRanges();
void CheckVirtualValidation();
void CheckStatistics();
void CheckStackStatistics();
void CheckTransfer();

}

#endif
