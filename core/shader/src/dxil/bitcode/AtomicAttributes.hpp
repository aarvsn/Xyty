#pragma once

#include <cstdint>
#include <span>
#include <unordered_map>

namespace LLVMBC { class AtomicRMWInst; }

namespace Xyty::Shader::Dxil::Bitcode {
struct AtomicAttributes {
    bool volatileAccess;
    std::uint32_t ordering;
    std::uint32_t scope;
};

namespace Detail {
// A function local thread_local keeps the per-thread map's initialisation
// function internal to one translation unit, which MinGW requires.
inline std::unordered_map<const LLVMBC::AtomicRMWInst*, AtomicAttributes>& AtomicAttributeMap() {
    thread_local std::unordered_map<const LLVMBC::AtomicRMWInst*, AtomicAttributes> attributes;
    return attributes;
}
}

inline void ResetAtomicAttributes() { Detail::AtomicAttributeMap().clear(); }

inline bool StoreAtomicAttributes(const LLVMBC::AtomicRMWInst& instruction, std::span<const std::uint64_t> values) {
    if (values.size() != 3 || values[0] > 1 || values[1] < 2 || values[1] > 6 || values[2] > UINT32_MAX) return false;
    AtomicAttributes attributes{values[0] != 0, static_cast<std::uint32_t>(values[1]), static_cast<std::uint32_t>(values[2])};
    return Detail::AtomicAttributeMap().emplace(&instruction, attributes).second;
}

const AtomicAttributes& GetAtomicAttributes(const LLVMBC::AtomicRMWInst& instruction);
}
