#pragma once

#include "../stream/Graphics.hpp"
#include <xyty/graphics/container/SerializedGraphicsState.hpp>

namespace Xyty::Graphics {
GraphicsPipelineDescription MakeSerializedFixedDescription(const Container::SerializedGraphicsFixedState& source);
}
