#include <xyty/platform/ExecutableMemory.hpp>

#include <cstdint>
#include <cstring>
#include <stdexcept>

namespace {

void Require(bool condition, const char* message) {
    if (!condition) throw std::runtime_error(message);
}

void CheckExecutableMemory() {
    // Emit `mov eax, 1337; ret` and prove the page flips execute correctly.
    Xyty::Platform::ExecutableMemory memory(4096);
    Require(memory.Get() != nullptr, "Executable memory was not allocated");
    const std::uint8_t code[] = {0xB8, 0x39, 0x05, 0x00, 0x00, 0xC3};
    std::memcpy(memory.Get(), code, sizeof(code));
    memory.MakeExecutable();
    int (*function)() = nullptr;
    auto* address = memory.Get();
    static_assert(sizeof(function) == sizeof(address));
    std::memcpy(&function, &address, sizeof(function));
    Require(function() == 1337, "Generated code did not execute");
}

}  // namespace

void CheckExecutableMemoryHost() { CheckExecutableMemory(); }
