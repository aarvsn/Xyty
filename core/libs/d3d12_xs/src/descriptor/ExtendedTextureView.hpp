#pragma once

#include "Descriptions.hpp"
#include <xyty/descriptor/Texture.hpp>

namespace Xyty::Graphics {
Descriptor::ImageWords EncodeTextureShaderViewX(const D3D12_RESOURCE_DESC& resource, const XboxShaderViewDescription& description);
}
