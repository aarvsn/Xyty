#include "Prepare.hpp"
#include "../AuditTarget.hpp"
#include "../Compilation.hpp"
#include <xyty/graphics/container/Fspx.hpp>
#include <xyty/graphics/container/FspxDispatch.hpp>
#include <xyty/graphics/container/FspxMetadata.hpp>
#include <xyty/shader/NativeCompute.hpp>
#include <xyty/shader/NativeRootArgumentWriter.hpp>
#include <xyty/shader/SerializedComputeSource.hpp>
#include <xyty/shader/SerializedRootArguments.hpp>
#include <Optimization/ResourceMaterializer.hpp>

Xyty::Shader::Tools::PreparedSerializedCompute Xyty::Shader::Tools::CompileSerializedCompute(std::span<const std::byte> data, std::span<const std::byte> root, std::uint32_t subgroupSize) {
    using namespace Graphics::Container;
    FspxView view(data);
    auto state = ReadSerializedComputeState(view.GetDispatchState());
    auto metadata = ReadSerializedComputeMetadata(view);
    auto layout = ReadRootSignatureLayout(root);
    auto roots = BuildSerializedComputeRoots(metadata.resources, layout);
    auto identity = HashSerializedComputeSource({view.GetDispatchState(), view.GetAuxiliaryState(), view.GetCode(), view.GetRecords()}, HashSerializedRootSignature(root), subgroupSize);
    auto target = AuditTarget();
    target.subgroupSize = subgroupSize;
    NativeFrontend frontend(view.GetCode(), state.waveSize);
    auto translated = LowerNativeCompute(frontend, state.shader, ShaderRecompiler::ShaderFloatMode{state.shader.floatControl, state.shader.dx10Clamp, state.shader.ieeeMode, false}, target);
    auto compiled = CompileCompute(translated.program, translated.input, target, {0, 0, 0, 128});
    auto plan = ShaderRecompiler::ResourceMaterializer{}.ExtractPlan(translated.program);

    auto registers = ReadResourceRegisters(plan, compiled.bindings.layout.userDataRegisters);
    (void)NativeRootArgumentWriter(layout, roots, registers, NativeRootBindingMode::SerializedSlots);
    auto artifact = MakeArtifact(std::move(compiled), {}, translated.input, identity);
    ValidateComputeArtifact(artifact);
    return {std::move(artifact), std::move(plan)};
}
