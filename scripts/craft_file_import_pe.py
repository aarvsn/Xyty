#!/usr/bin/env python3
"""Crafts a minimal AMD64 PE that imports the file API set.

The generated image is a valid relinker input: an executable section with a
`ret` entry point and an import directory with one api-ms-win-core-file
descriptor and one kernel32 descriptor. Running xyty_relink on it must
rewrite the file API set import to xytyfile.dll and leave kernel32.dll and
all thunk tables untouched.

Usage: craft_pe.py <output.exe>
"""
import struct
import sys

HEADER = 0x200
TEXT_RVA, TEXT_FILE, TEXT_SIZE = 0x1000, 0x200, 0x200
RDATA_RVA, RDATA_FILE, RDATA_SIZE = 0x2000, 0x400, 0x200


def put(data, offset, value, fmt):
    data[offset:offset + struct.calcsize(fmt)] = struct.pack(fmt, value)


def main() -> int:
    if len(sys.argv) != 2:
        print(__doc__, file=sys.stderr)
        return 2
    image = bytearray(0x600)

    # DOS header + PE signature.
    image[0:2] = b"MZ"
    put(image, 0x3C, 0x80, "<I")
    put(image, 0x80, 0x4550, "<I")          # PE\0\0
    put(image, 0x84, 0x8664, "<H")          # AMD64
    put(image, 0x86, 2, "<H")               # NumberOfSections
    put(image, 0x94, 240, "<H")             # SizeOfOptionalHeader
    put(image, 0x98, 0x20B, "<H")           # PE32+ magic

    # Optional header fields.
    put(image, 0x98 + 16, TEXT_RVA, "<I")   # AddressOfEntryPoint -> 0x1000
    put(image, 0x98 + 24, 0x140000000, "<Q")  # ImageBase
    put(image, 0x98 + 32, 0x1000, "<I")     # SectionAlignment
    put(image, 0x98 + 36, 0x200, "<I")      # FileAlignment
    put(image, 0x98 + 56, 0x3000, "<I")     # SizeOfImage
    put(image, 0x98 + 60, HEADER, "<I")     # SizeOfHeaders
    put(image, 0x98 + 108, 16, "<I")        # NumberOfRvaAndSizes

    # Data directories: imports at index 1 (0x98 + 112 + 8).
    put(image, 0x98 + 112 + 8, RDATA_RVA, "<I")
    put(image, 0x98 + 112 + 12, 20 * 3, "<I")

    # Section table at 0x98 + 240 = 0x188.
    names = [b".text\0\0\0", b".rdata\0\0"]
    for index, (name, rva, file, size, flags) in enumerate([
        (names[0], TEXT_RVA, TEXT_FILE, TEXT_SIZE, 0x60000020),
        (names[1], RDATA_RVA, RDATA_FILE, RDATA_SIZE, 0x40000040),
    ]):
        base = 0x188 + index * 40
        image[base:base + 8] = name
        put(image, base + 8, size, "<I")      # VirtualSize
        put(image, base + 12, rva, "<I")      # VirtualAddress
        put(image, base + 16, size, "<I")     # SizeOfRawData
        put(image, base + 20, file, "<I")     # PointerToRawData
        put(image, base + 36, flags, "<I")    # Characteristics

    # Executable code: a single ret at the entry point.
    image[TEXT_FILE] = 0xC3

    # Import descriptors at .rdata start: file API set, kernel32, terminator.
    file_name_rva = RDATA_RVA + 0x60
    kernel_name_rva = RDATA_RVA + 0x90
    file_iat_rva = RDATA_RVA + 0xE0
    kernel_iat_rva = RDATA_RVA + 0xF0
    hint_rva = RDATA_RVA + 0x110

    for index, (oft, name, iat) in enumerate([
        (RDATA_RVA + 0xC0, file_name_rva, file_iat_rva),
        (RDATA_RVA + 0xD0, kernel_name_rva, kernel_iat_rva),
    ]):
        base = RDATA_FILE + index * 20
        put(image, base + 0, oft, "<I")       # OriginalFirstThunk
        put(image, base + 12, name, "<I")     # Name
        put(image, base + 16, iat, "<I")      # FirstThunk

    # Import name strings.
    image[RDATA_FILE + 0x60:RDATA_FILE + 0x60 + 31] = b"api-ms-win-core-file-l1-1-0.dll\0"
    image[RDATA_FILE + 0x90:RDATA_FILE + 0x90 + 13] = b"kernel32.dll\0"

    # Hint/name entries and thunk tables.
    image[RDATA_FILE + 0x110:RDATA_FILE + 0x110 + 21] = b"\0\0GetFileAttributesW\0"
    image[RDATA_FILE + 0x130:RDATA_FILE + 0x130 + 14] = b"\0\0CreateFileW\0"
    put(image, RDATA_FILE + 0xC0, hint_rva, "<Q")
    put(image, RDATA_FILE + 0xC8, hint_rva + 0x20, "<Q")
    put(image, RDATA_FILE + 0xD0, hint_rva + 0x40, "<Q")
    put(image, RDATA_FILE + 0xE0, hint_rva, "<Q")
    put(image, RDATA_FILE + 0xE8, hint_rva + 0x20, "<Q")
    put(image, RDATA_FILE + 0xF0, hint_rva + 0x40, "<Q")

    with open(sys.argv[1], "wb") as handle:
        handle.write(image)
    return 0


if __name__ == "__main__":
    sys.exit(main())
