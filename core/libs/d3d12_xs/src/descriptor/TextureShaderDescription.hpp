#pragma once

#include <xyty/platform/Windows.hpp>
#include <xyty/descriptor/Texture.hpp>
#include <d3d12.h>

namespace Xyty::Graphics {
Descriptor::TextureViewDescription ReadTextureShaderView(const D3D12_RESOURCE_DESC& resource, const D3D12_SHADER_RESOURCE_VIEW_DESC* description, std::uint64_t address);
}
