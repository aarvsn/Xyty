#include "Factory.hpp"
#include "../workers/Configuration.hpp"
#include "../debug/Configuration.hpp"

#include <xyty/platform/WindowsError.hpp>
#include <xyty/Unimplemented.hpp>

#include <stdexcept>

std::int32_t Xyty::Storage::Factory::SetCpuAffinity(std::uint64_t affinity) {
    GetWorkerConfiguration().SetAffinity(affinity);
    return 0;
}

void Xyty::Storage::Factory::SetDebugFlags(std::uint32_t flags) {
    if ((flags & ~7U) != 0) throw std::invalid_argument("Unsupported DirectStorage debug flags");
    if ((flags & 4) != 0) XYTY_NOT_IMPLEMENTED();
    GetDebugFlags().store(flags, std::memory_order_relaxed);
}

std::int32_t Xyty::Storage::Factory::SetStagingBufferSize(std::uint32_t size) {
    stagingPool.SetSize(size);
    return 0;
}
