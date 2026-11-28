#include <xyty/platform/ExecutableMemory.hpp>
#include <xyty/platform/WindowsError.hpp>

#include <stdexcept>
#include <utility>

namespace Xyty::Platform {

ExecutableMemory::ExecutableMemory(std::size_t bytes) : size(bytes) {
    if (bytes == 0) throw std::invalid_argument("Executable memory size is zero");
    auto* memory = VirtualAlloc(nullptr, bytes, MEM_RESERVE | MEM_COMMIT, PAGE_READWRITE);
    if (memory == nullptr) Windows::ThrowLastError("Allocate executable memory");
    address = memory;
}

ExecutableMemory::~ExecutableMemory() {
    if (address != nullptr) VirtualFree(address, 0, MEM_RELEASE);
}

ExecutableMemory::ExecutableMemory(ExecutableMemory&& other) noexcept : address(other.address), size(other.size) {
    other.address = nullptr;
    other.size = 0;
}

ExecutableMemory& ExecutableMemory::operator=(ExecutableMemory&& other) noexcept {
    if (this != &other) {
        if (address != nullptr) VirtualFree(address, 0, MEM_RELEASE);
        address = std::exchange(other.address, nullptr);
        size = std::exchange(other.size, 0);
    }
    return *this;
}

void ExecutableMemory::MakeExecutable() {
    if (address == nullptr) throw std::logic_error("Executable memory is empty");
    DWORD previous = 0;
    if (!VirtualProtect(address, size, PAGE_EXECUTE_READ, &previous)) Windows::ThrowLastError("Protect executable memory");
    if (!FlushInstructionCache(GetCurrentProcess(), address, size)) Windows::ThrowLastError("Flush executable memory");
}

void ExecutableMemory::MakeWritable() {
    if (address == nullptr) throw std::logic_error("Executable memory is empty");
    DWORD previous = 0;
    if (!VirtualProtect(address, size, PAGE_READWRITE, &previous)) Windows::ThrowLastError("Protect writable memory");
}

void InvokeWindowsAbi(void* function, const void* firstArgument) {
    reinterpret_cast<void (*)(const void*)>(function)(firstArgument);
}

}  // namespace Xyty::Platform
