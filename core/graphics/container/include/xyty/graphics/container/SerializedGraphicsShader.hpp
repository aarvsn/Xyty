#pragma once

#include "NativeStage.hpp"

namespace Xyty::Graphics::Container {
struct SerializedGraphicsShaderState {
    NativeStageState shader;
    std::uint32_t userRegisters;
    std::uint32_t waveSize;
};

SerializedGraphicsShaderState ReadSerializedGraphicsShaderState(std::span<const std::byte> state, NativeHardwareStage stage);
}
