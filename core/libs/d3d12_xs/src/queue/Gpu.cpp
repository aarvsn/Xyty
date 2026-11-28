#include "Queue.hpp"
#include <xyty/vulkan/QueueBridge.hpp>

std::unique_lock<std::mutex> Xyty::Graphics::Queue::lockCommands() {
    std::unique_lock lock(commandMutex);
    if (gpu) gpu->Check();
    return lock;
}

Xyty::Vulkan::QueueBridge& Xyty::Graphics::Queue::getGpuBridge() {
    if (!gpu) {
        auto index = device->AcquireGpuQueue();
        try {
            auto created = std::make_unique<Vulkan::QueueBridge>(device->GetGpuContext(), *host, index);
            gpuQueueIndex = index;
            gpu = created.release();
        } catch (...) {
            device->ReleaseGpuQueue(index);
            throw;
        }
    }
    return *gpu;
}

void Xyty::Graphics::Queue::SubmitGpu(std::span<const VkCommandBuffer> commands) { auto lock = lockCommands(); getGpuBridge().Submit(commands); }
