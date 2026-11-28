#pragma once

#include <xyty/shader/Artifact.hpp>
#include <xyty/shader/ComputeCompiler.hpp>

namespace Xyty::Shader::Tools {
ComputeArtifact CompileDxil(std::span<const std::byte> code);
ComputeArtifact CompileNative(std::span<const std::byte> code);
void CheckArtifactGpu(const ComputeArtifact& artifact);
ComputeArtifact MakeArtifact(ComputeCompilation result, std::span<const BufferBinding> buffers, const ShaderRecompiler::ShaderComputeInputInfo& input, const ShaderDigest& source);
}
