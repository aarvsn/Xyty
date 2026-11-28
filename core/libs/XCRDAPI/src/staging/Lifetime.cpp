#include "Pool.hpp"

#include <utility>

Xyty::Storage::StagingLease::StagingLease(StagingPool* owner, std::size_t first, std::size_t count, std::span<std::byte> bytes) : owner(owner), first(first), count(count), bytes(bytes) {}

Xyty::Storage::StagingLease::StagingLease(StagingLease&& other) noexcept : owner(std::exchange(other.owner, nullptr)), first(other.first), count(other.count), bytes(other.bytes) {}

Xyty::Storage::StagingLease::~StagingLease() {
    if (owner) owner->release(first, count);
}

std::span<std::byte> Xyty::Storage::StagingLease::Get() const { return bytes; }

Xyty::Storage::StorageObjectRegistration::StorageObjectRegistration() {
    GetStagingPool().RegisterObject();
}

Xyty::Storage::StorageObjectRegistration::~StorageObjectRegistration() {
    GetStagingPool().UnregisterObject();
}
