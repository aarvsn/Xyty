#include <xyty/vulkan/Image.hpp>
#include <utility>

Xyty::Vulkan::Image::Image(Context& context, const ImageDescription& description) : context(context), description(description) {
    try {
        create();
        allocate();
    } catch (...) { release(); throw; }
}

Xyty::Vulkan::Image::Image(Image&& other) noexcept : context(other.context), description(other.description), image(std::exchange(other.image, VK_NULL_HANDLE)), memory(std::exchange(other.memory, VK_NULL_HANDLE)), allocationSize(std::exchange(other.allocationSize, 0)) {}

Xyty::Vulkan::Image::~Image() { release(); }

void Xyty::Vulkan::Image::release() noexcept {
    const auto& functions = context.GetFunctions();
    if (image) functions.destroyImage(context.GetDevice(), image, nullptr);
    if (memory) functions.freeMemory(context.GetDevice(), memory, nullptr);
}
