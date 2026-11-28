#include <xyty/layout/Texture.hpp>

const Xyty::Address::Context& Xyty::Layout::GetTextureAddressContext() {
    static const Address::Context context(Address::SeriesXHardware);
    return context;
}

Xyty::Address::SurfaceLayout Xyty::Layout::ComputeTextureSurface(const TextureDescription& description, std::span<Address::MipLayout> mips) {
    return GetTextureAddressContext().Compute(DescribeTextureSurface(description), mips);
}
