#pragma once

#include <xyty/platform/Windows.hpp>
#include <d3d12.h>
#include <cstddef>
#include <cstdint>
#include <span>
#include <xyty/graphics/container/RootSignature.hpp>
#include <xyty/shader/SerializedComputeSource.hpp>

namespace Xyty::Graphics {
class RootDescription {
public:
    explicit RootDescription(std::span<const std::byte> data);
    ~RootDescription() { owner->Release(); }
    RootDescription(const RootDescription&) = delete;
    RootDescription& operator=(const RootDescription&) = delete;
    const D3D12_VERSIONED_ROOT_SIGNATURE_DESC& GetDescription() const noexcept { return description; }
    std::uint32_t GetFlags() const noexcept { return flags; }
    const Container::RootSignatureLayout& GetLayout() const noexcept { return layout; }
    const Shader::ShaderDigest& GetSourceDigest() const noexcept { return sourceDigest; }

private:
    ID3D12VersionedRootSignatureDeserializer* owner;
    D3D12_VERSIONED_ROOT_SIGNATURE_DESC description;
    std::uint32_t flags;
    Container::RootSignatureLayout layout;
    Shader::ShaderDigest sourceDigest;
};
}
