#pragma once

#include <xyty/shader/Artifact.hpp>
#include <xyty/shader/ResourcePlan.hpp>
#include <xyty/shader/SerializedComputeSource.hpp>

namespace Xyty::Graphics {
struct PreparedNativeCompute {
    Shader::ComputeArtifact shader;
    ShaderRecompiler::IrResourcePlan resources;
};

PreparedNativeCompute LoadPreparedNativeCompute(const Shader::SerializedComputeSource& source, const Shader::ShaderDigest& root, std::uint32_t subgroupSize);
}
