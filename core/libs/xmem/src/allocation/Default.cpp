#include "Attributes.hpp"
#include "Heap.hpp"

#include <xmem.hpp>

#include <algorithm>

void* XMemAllocDefault(std::size_t size, std::uint64_t attributes) noexcept(false) {
    if (size == 0) return nullptr;
    auto decoded = Xyty::XMem::DecodeAttributes(attributes);
    if (decoded.MemoryType != 0) {
        constexpr std::size_t pageSizes[]{4096, 65536, 2097152};
        decoded.Alignment = std::max(decoded.Alignment, pageSizes[decoded.PageSize]);
    }
    return Xyty::XMem::GetHeap().Allocate(size, attributes, decoded.Alignment);
}

void XMemFreeDefault(void* allocation, std::uint64_t attributes) noexcept(false) {
    Xyty::XMem::DecodeAttributes(attributes);
    Xyty::XMem::GetHeap().Free(allocation, attributes);
}
