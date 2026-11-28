#pragma once

#include "../State.hpp"
#include "../stream/Description.hpp"

namespace Xyty::Graphics {
PipelineState* CreatePreparedGraphics(Device& device, const PipelineStream& stream);
}
