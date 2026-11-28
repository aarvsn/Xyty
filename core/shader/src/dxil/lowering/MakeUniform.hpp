#pragma once

namespace LLVMBC { class CallInst; }
namespace ShaderRecompiler { class IrBuilder; class IrValue; class IrProgram; }

namespace Xyty::Shader::Dxil {
class ScalarLowering;
ShaderRecompiler::IrValue& LowerMakeUniform(const LLVMBC::CallInst& instruction, ScalarLowering& scalar, ShaderRecompiler::IrBuilder& builder, ShaderRecompiler::IrProgram& program, unsigned bits);
}
