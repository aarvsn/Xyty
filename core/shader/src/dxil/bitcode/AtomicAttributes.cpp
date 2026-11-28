#include "AtomicAttributes.hpp"
#include <stdexcept>

const Xyty::Shader::Dxil::Bitcode::AtomicAttributes& Xyty::Shader::Dxil::Bitcode::GetAtomicAttributes(const LLVMBC::AtomicRMWInst& instruction) {
    auto& attributes = Detail::AtomicAttributeMap();
    auto found = attributes.find(&instruction);
    if (found == attributes.end()) throw std::runtime_error("DXIL atomic memory attributes are unavailable");
    return found->second;
}
