#include "Fixture.hpp"
#include "Fixtures.hpp"
#include "ComputeCompiler.hpp"
#include "Target.hpp"

#include "TransferFixture.hpp"
#include "FloatFixture.hpp"
#include "LocalFixture.hpp"
#include "ConstantFixture.hpp"
#include <xyty/vulkan/Context.hpp>
#include <spirv/unified1/spirv.hpp>

void CheckNativeInvocations(Xyty::Vulkan::Context& context);
void CheckSpannedRuntime(Xyty::Vulkan::Context& context);
void CheckHalfCasts(Xyty::Vulkan::Context& context);
void CheckHalfMemory(Xyty::Vulkan::Context& context);
void CheckHalfExtrema(Xyty::Vulkan::Context& context);
void CheckNativeBuffers(Xyty::Vulkan::Context& context);

namespace BufferTests {
void CheckGpu(Xyty::Vulkan::Context& context, const Xyty::Shader::Dxil::ComputeCompilation& shader, std::uint32_t expected);
void CheckGlobalConstants(Xyty::Vulkan::Context& context);
void CheckFloatBits(Xyty::Vulkan::Context& context);
void CheckBufferBarriers(Xyty::Vulkan::Context& context);
void CheckAddressLoads(Xyty::Vulkan::Context& context);
void CheckIntegerTernary(Xyty::Vulkan::Context& context);
void CheckIntegerMinMax(Xyty::Vulkan::Context& context);
void CheckStructuredPhi(Xyty::Vulkan::Context& context);
void CheckWideStorage(Xyty::Vulkan::Context& context);
void CheckSharedAtomic(Xyty::Vulkan::Context& context);
void CheckMakeUniform(Xyty::Vulkan::Context& context);
void CheckLaneSwizzle(Xyty::Vulkan::Context& context);
void CheckConditionalMask(Xyty::Vulkan::Context& context);
void CheckReadLane(Xyty::Vulkan::Context& context);
void CheckPredication(Xyty::Vulkan::Context& context);
void CheckUniformLoop(Xyty::Vulkan::Context& context);
void CheckBitCount64(Xyty::Vulkan::Context& context);
void CheckMaskBitCount64(Xyty::Vulkan::Context& context);
void CheckGlobalIntegerAtomic(Xyty::Vulkan::Context& context);
void CheckDxilFirstLane(Xyty::Vulkan::Context& context);
void CheckBallot64(Xyty::Vulkan::Context& context);
void CheckWave64Control(Xyty::Vulkan::Context& context);
void CheckWave64Runtime(Xyty::Vulkan::Context& context);
}
void CheckRuntimeComputeMemory(Xyty::Vulkan::Context& context);

namespace {
void CheckPackedField(Xyty::Vulkan::Context& context, unsigned byteOffset, std::uint32_t expected) {
    using namespace ShaderRecompiler;
    BufferTests::Fixture fixture(true);
    auto* load = fixture.Load(16, 1, byteOffset);
    fixture.WriteOutput(fixture.Extract(load, 0));
    auto& program = fixture.Finish();
    auto target = BufferTests::Target();
    ShaderComputeInputInfo input;
    input.threadsNum[0] = input.threadsNum[1] = input.threadsNum[2] = 1;
    input.waveSize = input.hostSubgroupSize = 32;
    auto result = Xyty::Shader::CompileCompute(program, input, target, {0, 0, 0, 128});
    Fixtures::Require(result.code.size() >= 5 && result.code[0] == 0x07230203);
    bool physicalAddress = false;
    for (std::size_t offset = 5; offset < result.code.size();) {
        auto words = result.code[offset] >> 16;
        auto opcode = result.code[offset] & 65535;
        Fixtures::Require(words != 0 && words <= result.code.size() - offset);
        if (opcode == spv::OpTypeInt || opcode == spv::OpTypeFloat) Fixtures::Require(words >= 3 && result.code[offset + 2] != 16);
        if (opcode == spv::OpCapability) {
            Fixtures::Require(words == 2);
            auto capability = result.code[offset + 1];
            Fixtures::Require(capability != spv::CapabilityInt16 && capability != spv::CapabilityFloat16 && capability != spv::CapabilityStorageBuffer16BitAccess);
            physicalAddress |= capability == spv::CapabilityPhysicalStorageBufferAddresses;
        }
        offset += words;
    }
    Fixtures::Require(physicalAddress && program.Info().usesDma && program.Info().bdaWrites);
    BufferTests::CheckGpu(context, result, expected);
}
}

void BufferTests::CheckSpirv() {
    Xyty::Vulkan::Context context(0);
    CheckRuntimeComputeMemory(context);
    CheckPackedField(context, 28, 0xBEBB);
    CheckPackedField(context, 30, 0xC4C1);
    CheckThreads(context);
    CheckTransfers(context);
    CheckFloats(context);
    CheckFloatTransfers(context);
    CheckLocals(context);
    CheckGlobalConstants(context);
    CheckSharedGpu(context);
    CheckBufferBarriers(context);
    CheckAddressLoads(context);
    CheckIntegerTernary(context);
    CheckIntegerMinMax(context);
    CheckStructuredPhi(context);
    CheckWideStorage(context);
    CheckSharedAtomic(context);
    CheckMakeUniform(context);
    CheckLaneSwizzle(context);
    CheckConditionalMask(context);
    CheckReadLane(context);
    CheckPredication(context);
    CheckUniformLoop(context);
    CheckBitCount64(context);
    CheckMaskBitCount64(context);
    CheckGlobalIntegerAtomic(context);
    CheckDxilFirstLane(context);
    CheckBallot64(context);
    CheckWave64Control(context);
    CheckWave64Runtime(context);
    CheckSpannedRuntime(context);
    CheckNativeInvocations(context);
    CheckConstants(context);
    CheckBitFields(context);
    CheckUnaryBitsGpu(context);
    CheckNativeGpu(context);
    CheckNativeArguments(context);
    CheckNativeBuffers(context);
    CheckNativeFma(context);
    CheckFirstLaneGpu(context);
    CheckBallotLoopGpu(context);
    CheckBufferArgumentGpu(context);
    CheckLegacyHalfGpu(context);
    CheckFloatMinMax(context);
    CheckFloatBits(context);
    CheckHalfCasts(context);
    CheckHalfMemory(context);
    CheckHalfExtrema(context);
    CheckReciprocalSqrt(context);
    CheckFloatMinMax3(context);
    CheckFloatMad(context);
    CheckFloatDot(context);
    CheckFloatDivision(context);
    CheckWaveFirstGpu(context);
    CheckWaveCountGpu(context);
    CheckWaveBuiltinsGpu(context);
    CheckWaveIntegerGpu(context);
    CheckWaveReductionGpu(context);
    CheckGlobalFloatAtomicGpu(context);
    CheckGlobalStoreGpu(context);
    CheckBufferAtomicGpu(context);
    CheckUndefGpu(context);
    CheckTypedLoadGpu(context);
}
