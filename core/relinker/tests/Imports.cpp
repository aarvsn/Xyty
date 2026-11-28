#include "Tests.hpp"
#include "Fixtures.hpp"
#include <xyty/relinker/Image.hpp>

#include <cstring>
#include <string>

namespace {

using Xyty::Relinker::Image;
using Xyty::Relinker::Tests::Put;

// Builds a PE image with two import descriptors (api-ms-win-core-file and
// kernel32) and one delay import descriptor (api-ms-win-core-file with RVA
// attributes), each with hint/name and thunk tables, and returns it together
// with the RVAs of the pieces the test verifies.
//
// Layout: headers 0x000-0x200, one data section at RVA 0x1000 backed by file
// offset 0x200 (so file offset = RVA - 0xE00), file size 0x600.
//   RVA 0x1000  import descriptors (2 + terminator)
//   RVA 0x10F0  delay import descriptors (1 + terminator)
//   RVA 0x1200  import name strings
//   RVA 0x1300  hint/name entries
//   RVA 0x1360  lookup and address tables
struct ImportFixture {
    std::vector<std::byte> bytes;
    std::uint32_t fileName = 0;
    std::uint32_t kernelName = 0;
    std::uint32_t delayName = 0;
    std::uint32_t fileIat = 0;
    std::uint32_t kernelIat = 0;
    std::uint32_t delayIat = 0;
};

ImportFixture BuildImportFixture() {
    ImportFixture fixture;
    auto& bytes = fixture.bytes = std::vector<std::byte>(0x600);
    Put<std::uint16_t>(bytes, 0, 0x5A4D);
    Put<std::uint32_t>(bytes, 0x3C, 0x80);
    Put<std::uint32_t>(bytes, 0x80, 0x4550);
    Put<std::uint16_t>(bytes, 0x84, 0x8664);
    Put<std::uint16_t>(bytes, 0x86, 1);
    Put<std::uint16_t>(bytes, 0x94, 240);
    Put<std::uint16_t>(bytes, 0x98, 0x20B);
    Put<std::uint64_t>(bytes, 0xB0, 0x140000000ULL);
    Put<std::uint32_t>(bytes, 0xB8, 0x1000);
    Put<std::uint32_t>(bytes, 0xBC, 0x200);
    Put<std::uint32_t>(bytes, 0xD0, 0x2000);
    Put<std::uint32_t>(bytes, 0xD4, 0x200);
    Put<std::uint32_t>(bytes, 0x104, 16);
    // Data directory 1 (imports) at 0x110 and 13 (delay imports) at 0x170;
    // the directory table starts at optional header + 112 = 0x108.
    Put<std::uint32_t>(bytes, 0x110, 0x1000);
    Put<std::uint32_t>(bytes, 0x114, 20 * 3);
    Put<std::uint32_t>(bytes, 0x170, 0x10F0);
    Put<std::uint32_t>(bytes, 0x174, 32 * 2);
    // Section table at 0x188: one data section, RVA 0x1000, file 0x200.
    Put<std::uint32_t>(bytes, 0x190, 0x1000);
    Put<std::uint32_t>(bytes, 0x194, 0x1000);
    Put<std::uint32_t>(bytes, 0x198, 0x400);
    Put<std::uint32_t>(bytes, 0x19C, 0x200);
    Put<std::uint32_t>(bytes, 0x1AC, 0x40000040);

    fixture.fileName = 0x1200;
    fixture.kernelName = 0x1220;
    fixture.delayName = 0x1240;
    fixture.fileIat = 0x1388;
    fixture.kernelIat = 0x13A0;
    fixture.delayIat = 0x13B0;

    auto putString = [&](std::uint32_t rva, const char* text) {
        std::memcpy(bytes.data() + (rva - 0xE00), text, std::strlen(text) + 1);
    };
    putString(fixture.fileName, "api-ms-win-core-file-l1-1-0.dll");
    putString(fixture.kernelName, "kernel32.dll");
    putString(fixture.delayName, "api-ms-win-core-file-l2-1-0.dll");

    // Normal import descriptors at RVA 0x1000: OriginalFirstThunk,
    // TimeDateStamp, ForwarderChain, Name, FirstThunk.
    Put<std::uint32_t>(bytes, 0x200 + 0, 0x1360);
    Put<std::uint32_t>(bytes, 0x200 + 12, fixture.fileName);
    Put<std::uint32_t>(bytes, 0x200 + 16, fixture.fileIat);
    Put<std::uint32_t>(bytes, 0x214 + 0, 0x1378);
    Put<std::uint32_t>(bytes, 0x214 + 12, fixture.kernelName);
    Put<std::uint32_t>(bytes, 0x214 + 16, fixture.kernelIat);
    // 0x228 is the all-zero terminator.

    // Delay import descriptor at RVA 0x10F0 with RVA attributes: grAttrs,
    // szName, phmod, pIAT, pINT, pBoundIAT, pUnloadIAT, dwTimeStamp.
    Put<std::uint32_t>(bytes, 0x2F0 + 0, 1);
    Put<std::uint32_t>(bytes, 0x2F0 + 4, fixture.delayName);
    Put<std::uint32_t>(bytes, 0x2F0 + 8, 0x13D0);
    Put<std::uint32_t>(bytes, 0x2F0 + 12, fixture.delayIat);
    Put<std::uint32_t>(bytes, 0x2F0 + 16, 0x13C0);
    // 0x310 is the all-zero terminator.

    // Hint/name entries at RVA 0x1300: a hint word, the export name, a NUL
    // and alignment padding; each entry starts at an even RVA.
    std::memcpy(bytes.data() + 0x500, "\0\0GetFileAttributesW\0", 21);
    std::memcpy(bytes.data() + 0x516, "\0\0CreateFileW\0", 14);
    std::memcpy(bytes.data() + 0x526, "\0\0FindFirstStreamW\0", 19);
    std::memcpy(bytes.data() + 0x53A, "\0\0WriteFile\0", 13);

    // Lookup tables (INT) and address tables (IAT) with name thunks by RVA.
    Put<std::uint64_t>(bytes, 0x560, 0x1300);  // INT of the file descriptor
    Put<std::uint64_t>(bytes, 0x568, 0x1316);
    Put<std::uint64_t>(bytes, 0x570, 0);
    Put<std::uint64_t>(bytes, 0x578, 0x133A);  // INT of the kernel descriptor
    Put<std::uint64_t>(bytes, 0x580, 0);
    Put<std::uint64_t>(bytes, 0x588, 0x1300);  // IAT of the file descriptor
    Put<std::uint64_t>(bytes, 0x590, 0x1316);
    Put<std::uint64_t>(bytes, 0x598, 0);
    Put<std::uint64_t>(bytes, 0x5A0, 0x133A);  // IAT of the kernel descriptor
    Put<std::uint64_t>(bytes, 0x5A8, 0);
    Put<std::uint64_t>(bytes, 0x5B0, 0x1326);  // IAT of the delay descriptor
    Put<std::uint64_t>(bytes, 0x5B8, 0);
    Put<std::uint64_t>(bytes, 0x5C0, 0x1326);  // INT of the delay descriptor
    Put<std::uint64_t>(bytes, 0x5C8, 0);
    return fixture;
}

std::string ReadString(std::span<const std::byte> bytes, std::uint32_t rva) {
    auto offset = rva - 0xE00;
    std::string result;
    while (bytes[offset] != std::byte{}) result += static_cast<char>(bytes[offset++]);
    return result;
}

}  // namespace

void Xyty::Relinker::Tests::CheckImportRedirection() {
    auto fixture = BuildImportFixture();
    auto fileIat = std::vector<std::byte>(fixture.bytes.begin() + 0x588, fixture.bytes.begin() + 0x5A0);
    auto delayIat = std::vector<std::byte>(fixture.bytes.begin() + 0x5B0, fixture.bytes.begin() + 0x5C0);
    auto thunk = std::vector<std::byte>(fixture.bytes.begin() + 0x560, fixture.bytes.begin() + 0x578);

    Image image(std::move(fixture.bytes));
    auto redirected = image.RedirectImportDlls("api-ms-win-core-file", "xytyfile.dll");
    Require(redirected == 2, "Expected the file API set import and delay import to be redirected");
    Require(image.RedirectImportDlls("api-ms-win-core-file", "xytyfile.dll") == 0, "Redirecting twice must not match again");

    auto bytes = image.GetBytes();
    Require(ReadString(bytes, fixture.fileName) == "xytyfile.dll", "File API set import name was not rewritten");
    Require(ReadString(bytes, fixture.delayName) == "xytyfile.dll", "File API set delay import name was not rewritten");
    Require(ReadString(bytes, fixture.kernelName) == "kernel32.dll", "Unrelated import names must not change");
    // The tail of the original string storage must be zero padded.
    auto storage = bytes.subspan(fixture.fileName - 0xE00, 31);
    Require(storage[12] == std::byte{} && storage[30] == std::byte{}, "Redirected name storage must be zero padded");
    // Address and lookup tables must be untouched.
    Require(std::equal(fileIat.begin(), fileIat.end(), bytes.begin() + 0x588), "File import address table must not change");
    Require(std::equal(delayIat.begin(), delayIat.end(), bytes.begin() + 0x5B0), "Delay import address table must not change");
    Require(std::equal(thunk.begin(), thunk.end(), bytes.begin() + 0x560), "Lookup table must not change");
    // ImportSlots still reports the bound slots after the redirect.
    auto slots = image.ImportSlots();
    Require(slots.count(fixture.fileIat) == 1 && slots.count(fixture.fileIat + 8) == 1, "File import slots must stay bound");
    Require(slots.count(fixture.kernelIat) == 1, "Kernel import slot must stay bound");
    Require(slots.count(fixture.delayIat) == 1, "Delay import slot must stay bound");

    // An oversized replacement must be rejected instead of corrupting storage.
    auto second = BuildImportFixture();
    Image narrow(std::move(second.bytes));
    try {
        (void)narrow.RedirectImportDlls("kernel32", "a-very-long-replacement-name.dll");
        Require(false, "Oversized redirect target must be rejected");
    } catch (const std::runtime_error&) {
    }
}
