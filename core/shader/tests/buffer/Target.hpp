#pragma once

#include <xyty/shader/ComputeCompiler.hpp>
#include <spirv/unified1/spirv.hpp>

namespace Xyty::Vulkan { class Context; }

namespace BufferTests {
inline ShaderRecompiler::SpirvTargetOptions Target() {
    static constexpr std::array<std::uint32_t, 5> capabilities{spv::CapabilityShader, spv::CapabilityInt64, spv::CapabilityGroupNonUniform, spv::CapabilityPhysicalStorageBufferAddresses, spv::CapabilityStorageBuffer8BitAccess};
    static constexpr std::array<std::string_view, 3> extensions{"SPV_KHR_storage_buffer_storage_class", "SPV_KHR_physical_storage_buffer", "SPV_KHR_8bit_storage"};
    ShaderRecompiler::SpirvTargetOptions target{};
    target.vulkanVersion = 0x00402000;
    target.spirvVersion = 0x00010500;
    target.subgroupSize = 32;
    target.bdaAbiVersion = 1;
    target.supportedCapabilities = capabilities;
    target.supportedExtensions = extensions;
    return target;
}

void RunGpu(Xyty::Vulkan::Context& context, const Xyty::Shader::ComputeCompilation& shader, std::span<const std::uint32_t> expected, const std::array<std::uint32_t, 3>& groups, std::span<const std::byte> inputData = {}, std::span<const std::uint32_t> userData = {}, std::span<const std::byte> outputData = {});
void CheckGlobalFloatAtomicGpu(Xyty::Vulkan::Context& context);
void CheckGlobalStoreGpu(Xyty::Vulkan::Context& context);
void CheckBufferAtomicGpu(Xyty::Vulkan::Context& context);
void CheckUndefGpu(Xyty::Vulkan::Context& context);
void CheckTypedLoadGpu(Xyty::Vulkan::Context& context);
void CheckThreads(Xyty::Vulkan::Context& context);
void CheckNativeGpu(Xyty::Vulkan::Context& context);
void CheckNativeArguments(Xyty::Vulkan::Context& context);
void CheckNativeFma(Xyty::Vulkan::Context& context);
void CheckFirstLaneGpu(Xyty::Vulkan::Context& context);
void CheckBallotLoopGpu(Xyty::Vulkan::Context& context);
void CheckBufferArgumentGpu(Xyty::Vulkan::Context& context);
void CheckLegacyHalfGpu(Xyty::Vulkan::Context& context);
void CheckFloatMinMax(Xyty::Vulkan::Context& context);
void CheckFloatMinMax3(Xyty::Vulkan::Context& context);
void CheckFloatMad(Xyty::Vulkan::Context& context);
void CheckFloatDot(Xyty::Vulkan::Context& context);
void CheckFloatDivision(Xyty::Vulkan::Context& context);
void CheckReciprocalSqrt(Xyty::Vulkan::Context& context);
void CheckWaveFirstGpu(Xyty::Vulkan::Context& context);
void CheckWaveCountGpu(Xyty::Vulkan::Context& context);
void CheckWaveBuiltinsGpu(Xyty::Vulkan::Context& context);
void CheckUnaryBitsGpu(Xyty::Vulkan::Context& context);
void CheckWaveIntegerGpu(Xyty::Vulkan::Context& context);
void CheckSharedGpu(Xyty::Vulkan::Context& context);
void CheckWaveReductionGpu(Xyty::Vulkan::Context& context);
void CheckWaveReductionInvalid();
}
