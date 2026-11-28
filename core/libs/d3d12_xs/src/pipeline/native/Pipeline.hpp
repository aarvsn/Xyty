#pragma once

#include "Prepared.hpp"
#include "../../root/Signature.hpp"
#include <xyty/shader/NativeShaderArguments.hpp>
#include <xyty/shader/runtime/ComputePipeline.hpp>

namespace Xyty::Graphics {
class NativeComputePipeline {
public:
    NativeComputePipeline(Device& device, const RootSignature& root, PreparedNativeCompute prepared, std::span<const Container::NativeRootBinding> roots) : resourcePlan(std::move(prepared.resources)), arguments(resourcePlan, root.GetLayout(), roots, prepared.shader.userRegisters, Shader::NativeRootBindingMode::SerializedSlots), pipeline(device.GetGpuContext(), prepared.shader) {}
    const Shader::Runtime::ComputePipeline& GetPipeline() const noexcept { return pipeline; }
    const Shader::NativeShaderArguments& GetArguments() const noexcept { return arguments; }

private:
    ShaderRecompiler::IrResourcePlan resourcePlan;
    Shader::NativeShaderArguments arguments;
    Shader::Runtime::ComputePipeline pipeline;
};
}
