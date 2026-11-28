#include "Tests.hpp"
#include <xyty/platform/ExecutableMemory.hpp>
#include <algorithm>
#include <cstring>

void Xyty::Relinker::Tests::CheckExecution() {
    Decoder decoder;
    std::array<std::uint8_t, 9> source{0x49, 0x89, 0xC9, 0x66, 0x41, 0x0F, 0xAE, 0x31, 0xC3};
    auto code = std::as_bytes(std::span(source)).subspan(3, 5);
    auto replacement = decoder.LowerWriteback(decoder.Decode(code), code);
    Require(replacement.has_value(), "Native cache operation was not lowered");
    std::memcpy(source.data() + 3, replacement->bytes.data(), replacement->length);
    Xyty::Platform::ExecutableMemory memory(4096);
    std::memcpy(memory.Get(), source.data(), source.size());
    memory.MakeExecutable();
    alignas(64) std::array<std::byte, 64> data;
    data.fill(std::byte{0x73});
    // The stub forwards its first argument from RCX into R9, so the call
    // follows the Windows x64 convention on every host.
    Xyty::Platform::InvokeWindowsAbi(memory.Get(), data.data());
    Require(std::ranges::all_of(data, [](auto value) { return value == std::byte{0x73}; }), "Lowered native cache operation modified its data");
}
