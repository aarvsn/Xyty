#ifndef XYTY_PLATFORM_EXECUTABLE_MEMORY_HPP
#define XYTY_PLATFORM_EXECUTABLE_MEMORY_HPP

// Portable executable memory for tests and host tooling.
//
// The relinker tests generate small code stubs and execute them to prove the
// lowered instruction sequences behave. Windows uses VirtualAlloc with
// VirtualProtect flips; POSIX hosts use mmap with mprotect. Both paths are
// exercised in CI (Windows runners and Linux runners).

#include <cstddef>

namespace Xyty::Platform {

class ExecutableMemory {
public:
    // Allocates `size` bytes of read-write page memory, rounded up to the
    // host page size. Throws std::system_error on failure.
    explicit ExecutableMemory(std::size_t size);
    ~ExecutableMemory();
    ExecutableMemory(ExecutableMemory&& other) noexcept;
    ExecutableMemory& operator=(ExecutableMemory&& other) noexcept;
    ExecutableMemory(const ExecutableMemory&) = delete;
    ExecutableMemory& operator=(const ExecutableMemory&) = delete;

    void* Get() const noexcept { return address; }
    std::size_t Size() const noexcept { return size; }

    // Flips the pages to read-execute and flushes the instruction cache.
    // Throws std::system_error on failure.
    void MakeExecutable();

    // Flips the pages back to read-write so generated code can be replaced.
    // Throws std::system_error on failure.
    void MakeWritable();

private:
    void* address = nullptr;
    std::size_t size = 0;
};

// Invokes generated code that follows the Windows x64 calling convention
// (first argument in RCX). The relinker's generated helpers keep the console
// ABI, so hosts with a different convention bridge the first argument into
// RCX before the call.
void InvokeWindowsAbi(void* function, const void* firstArgument);

}  // namespace Xyty::Platform

#endif
