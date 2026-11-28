#pragma once

#include <xyty/shader/Compute.hpp>

namespace LLVMBC { class Module; class Function; }

namespace Xyty::Shader::Dxil {
struct ComputeEntry {
    ComputeInfo info;
    const LLVMBC::Function* function;
};

ComputeEntry ReadComputeEntry(const LLVMBC::Module& module);
}
