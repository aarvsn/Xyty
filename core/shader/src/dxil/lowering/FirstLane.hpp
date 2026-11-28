#pragma once

namespace LLVMBC { class CallInst; }
namespace ShaderRecompiler { class IrBuilder; class IrValue; class IrProgram; }

namespace Xyty::Shader::Dxil {
class ScalarLowering;
ShaderRecompiler::IrValue& LowerFirstLane(const LLVMBC::CallInst& instruction, ScalarLowering& scalar, ShaderRecompiler::IrBuilder& builder, const ShaderRecompiler::IrProgram& program, unsigned bits, bool floating = false);
}
