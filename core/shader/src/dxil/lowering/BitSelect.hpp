#pragma once

namespace LLVMBC { class CallInst; }
namespace ShaderRecompiler { class IrBuilder; class IrValue; }

namespace Xyty::Shader::Dxil {
class ScalarLowering;
ShaderRecompiler::IrValue& LowerBitSelect(const LLVMBC::CallInst& instruction, ScalarLowering& scalar, ShaderRecompiler::IrBuilder& builder);
}
