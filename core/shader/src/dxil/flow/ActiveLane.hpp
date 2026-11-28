#pragma once

namespace ShaderRecompiler { class IrValue; }

namespace Xyty::Shader::Dxil::Flow {
bool ReadsActiveLane(const ShaderRecompiler::IrValue& read, unsigned waveSize);
}
