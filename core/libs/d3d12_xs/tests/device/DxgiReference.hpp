#pragma once

#include "../../src/dxgi/Object.hpp"

namespace Xyty::Graphics::Tests {
ComOwner<IDXGIOutput1> GetReferenceOutput(LUID adapter);
}
