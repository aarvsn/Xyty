#pragma once

#include <xyty/relinker/Cpu.hpp>
#include <optional>

namespace Xyty::Relinker {
std::optional<bool> GetScalarSupport(const CpuState& state, ZydisISASet isa);
std::optional<bool> GetVectorSupport(const CpuState& state, ZydisISASet isa);
}
