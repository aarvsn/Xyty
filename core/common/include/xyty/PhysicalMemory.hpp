#ifndef XYTY_PHYSICAL_MEMORY_HPP
#define XYTY_PHYSICAL_MEMORY_HPP

#include <cstddef>
#include <cstdint>
#include <span>

namespace Xyty {

inline constexpr std::size_t PhysicalPageSize = 65536;

struct IPhysicalPageLease {
    virtual std::size_t GetPageCount() const noexcept = 0;
    virtual std::span<std::byte> GetPage(std::size_t index) const = 0;
    virtual std::span<std::byte> GetContiguousMemory() const noexcept = 0;
    virtual void Release() noexcept = 0;
};

}

extern "C" Xyty::IPhysicalPageLease* XytyAcquirePhysicalPages(std::size_t pageCount, const std::uint64_t* pageFrames) noexcept(false);
extern "C" Xyty::IPhysicalPageLease* XytyAcquireMappedPhysicalPages(const void* address, std::size_t pageCount) noexcept(false);

#endif
