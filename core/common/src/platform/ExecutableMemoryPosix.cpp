#include <xyty/platform/ExecutableMemory.hpp>

#include <sys/mman.h>
#include <unistd.h>

#include <cerrno>
#include <cstring>
#include <system_error>
#include <utility>

namespace {

[[noreturn]] void ThrowErrno(const char* operation) {
    throw std::system_error(errno, std::generic_category(), operation);
}

}  // namespace

namespace Xyty::Platform {

ExecutableMemory::ExecutableMemory(std::size_t bytes) : size(bytes) {
    if (bytes == 0) throw std::invalid_argument("Executable memory size is zero");
    auto pages = (bytes + getpagesize() - 1) / getpagesize();
    auto* memory = mmap(nullptr, pages * getpagesize(), PROT_READ | PROT_WRITE, MAP_PRIVATE | MAP_ANONYMOUS, -1, 0);
    if (memory == MAP_FAILED) ThrowErrno("Allocate executable memory");
    address = memory;
}

ExecutableMemory::~ExecutableMemory() {
    if (address != nullptr) munmap(address, size);
}

ExecutableMemory::ExecutableMemory(ExecutableMemory&& other) noexcept : address(other.address), size(other.size) {
    other.address = nullptr;
    other.size = 0;
}

ExecutableMemory& ExecutableMemory::operator=(ExecutableMemory&& other) noexcept {
    if (this != &other) {
        if (address != nullptr) munmap(address, size);
        address = std::exchange(other.address, nullptr);
        size = std::exchange(other.size, 0);
    }
    return *this;
}

void ExecutableMemory::MakeExecutable() {
    if (address == nullptr) throw std::logic_error("Executable memory is empty");
    if (mprotect(address, size, PROT_READ | PROT_EXEC) != 0) ThrowErrno("Protect executable memory");
    __builtin___clear_cache(reinterpret_cast<char*>(address), reinterpret_cast<char*>(address) + size);
}

void ExecutableMemory::MakeWritable() {
    if (address == nullptr) throw std::logic_error("Executable memory is empty");
    if (mprotect(address, size, PROT_READ | PROT_WRITE) != 0) ThrowErrno("Protect writable memory");
}

}  // namespace Xyty::Platform

// SysV passes the first argument in RDI; the generated helpers expect it in
// RCX. The thunk moves the argument and tail-jumps so the helper observes
// the same stack layout as a native Windows call.
asm(
    ".text\n"
    ".globl XytyInvokeWindowsAbiThunk\n"
    "XytyInvokeWindowsAbiThunk:\n"
    "    mov %rsi, %rcx\n"
    "    jmp *%rdi\n"
);

extern "C" void XytyInvokeWindowsAbiThunk(void* function, const void* argument);

namespace Xyty::Platform {

void InvokeWindowsAbi(void* function, const void* firstArgument) {
    XytyInvokeWindowsAbiThunk(function, firstArgument);
}

}  // namespace Xyty::Platform
