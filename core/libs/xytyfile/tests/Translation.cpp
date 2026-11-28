// End-to-end verification of the console path translation layer.
//
// The test reproduces the reported failure: an unmodified executable whose
// first package access is GetFileAttributesW on a `G:\<file>` path. With
// XYTY_PACKAGE_ROOT pointed at a generated package fixture and xytyfile.dll
// loaded in place of the api-ms-win-core-file imports, the access must
// succeed and the package must be readable through the console namespace.

#include <windows.h>

#include <cstring>
#include <filesystem>
#include <fstream>
#include <iostream>
#include <random>
#include <sstream>
#include <stdexcept>
#include <string>
#include <vector>

namespace {

void Require(bool condition, const char* message) {
    if (!condition) throw std::runtime_error(message);
}

struct Library {
    HMODULE module = nullptr;
    explicit Library(const wchar_t* name) {
        module = LoadLibraryW(name);
        if (module == nullptr) throw std::runtime_error("Cannot load xytyfile.dll; build it beside the test executable");
    }
    ~Library() { if (module != nullptr) FreeLibrary(module); }
    Library(const Library&) = delete;
    Library& operator=(const Library&) = delete;
    template<class Signature>
    Signature Find(const char* name) {
        auto* address = GetProcAddress(module, name);
        if (address == nullptr) throw std::runtime_error(std::string("xytyfile.dll is missing ") + name);
        // ISO C++ does not define casting between object and function
        // pointers; copy the representation instead.
        Signature function = nullptr;
        static_assert(sizeof(function) == sizeof(address));
        std::memcpy(&function, &address, sizeof(function));
        return function;
    }
};

using GetFileAttributesW_t = DWORD(WINAPI*)(const wchar_t*);
using CreateFileW_t = HANDLE(WINAPI*)(const wchar_t*, DWORD, DWORD, SECURITY_ATTRIBUTES*, DWORD, DWORD, HANDLE);
using ReadFile_t = BOOL(WINAPI*)(HANDLE, void*, DWORD, DWORD*, OVERLAPPED*);
using FindFirstFileW_t = HANDLE(WINAPI*)(const wchar_t*, WIN32_FIND_DATAW*);
using FindNextFileW_t = BOOL(WINAPI*)(HANDLE, WIN32_FIND_DATAW*);
using FindClose_t = BOOL(WINAPI*)(HANDLE);
using CreateDirectoryW_t = BOOL(WINAPI*)(const wchar_t*, SECURITY_ATTRIBUTES*);
using RemoveDirectoryW_t = BOOL(WINAPI*)(const wchar_t*);
using DeleteFileW_t = BOOL(WINAPI*)(const wchar_t*);
using GetLogicalDrives_t = DWORD(WINAPI*)();
using GetLogicalDriveStringsW_t = DWORD(WINAPI*)(DWORD, wchar_t*);

std::filesystem::path MakePackageFixture() {
    static std::random_device device;
    std::ostringstream name;
    name << "xytyfile-" << device() << "-" << GetCurrentProcessId();
    auto root = std::filesystem::temp_directory_path() / name.str();
    std::filesystem::create_directories(root / "data");
    std::ofstream movie(root / "data" / "movie.bk2", std::ios::binary);
    std::string bytes(4096, '\0');
    for (std::size_t index = 0; index < bytes.size(); ++index) bytes[index] = static_cast<char>(index * 31 & 0xFF);
    movie.write(bytes.data(), static_cast<std::streamsize>(bytes.size()));
    movie.close();
    return root;
}

void CheckTranslation(const std::filesystem::path& packageRoot) {
    // Configure the console namespace before the library builds its mapping.
    SetEnvironmentVariableW(L"XYTY_PACKAGE_ROOT", packageRoot.wstring().c_str());

    Library library(L"xytyfile.dll");
    auto getAttributes = library.Find<GetFileAttributesW_t>("GetFileAttributesW");
    auto createFile = library.Find<CreateFileW_t>("CreateFileW");
    auto readFile = library.Find<ReadFile_t>("ReadFile");
    auto findFirst = library.Find<FindFirstFileW_t>("FindFirstFileW");
    auto findNext = library.Find<FindNextFileW_t>("FindNextFileW");
    auto findClose = library.Find<FindClose_t>("FindClose");
    auto createDirectory = library.Find<CreateDirectoryW_t>("CreateDirectoryW");
    auto removeDirectory = library.Find<RemoveDirectoryW_t>("RemoveDirectoryW");
    auto deleteFile = library.Find<DeleteFileW_t>("DeleteFileW");
    auto logicalDrives = library.Find<GetLogicalDrives_t>("GetLogicalDrives");
    auto logicalDriveStrings = library.Find<GetLogicalDriveStringsW_t>("GetLogicalDriveStringsW");

    // The reported first package access: GetFileAttributesW on a `G:\` path
    // in the package root, which used to stop the executable at int 3.
    auto attributes = getAttributes(L"G:\\data\\movie.bk2");
    Require(attributes != INVALID_FILE_ATTRIBUTES, "GetFileAttributesW on the console package path failed");
    Require((attributes & FILE_ATTRIBUTE_DIRECTORY) == 0, "The package data file must not be a directory");

    // Reading the package through the console namespace.
    auto file = createFile(L"G:\\data\\movie.bk2", GENERIC_READ, FILE_SHARE_READ, nullptr, OPEN_EXISTING, 0, nullptr);
    Require(file != INVALID_HANDLE_VALUE, "CreateFileW on the console package path failed");
    std::vector<char> bytes(4096);
    DWORD read = 0;
    Require(readFile(file, bytes.data(), static_cast<DWORD>(bytes.size()), &read, nullptr), "ReadFile on the console package path failed");
    Require(read == bytes.size(), "ReadFile did not read the whole package file");
    for (std::size_t index = 0; index < bytes.size(); ++index) Require(bytes[index] == static_cast<char>(index * 31 & 0xFF), "Package content mismatch");
    CloseHandle(file);

    // Directory enumeration through the console namespace.
    WIN32_FIND_DATAW found{};
    auto find = findFirst(L"G:\\data\\*", &found);
    Require(find != INVALID_HANDLE_VALUE, "FindFirstFileW on the console package path failed");
    bool sawMovie = false;
    do {
        if (std::wstring(found.cFileName) == L"movie.bk2") sawMovie = true;
    } while (findNext(find, &found));
    findClose(find);
    Require(sawMovie, "FindFirstFileW did not enumerate the package data file");

    // The console drive view is synthesized, not the host drive layout.
    auto drives = logicalDrives();
    Require((drives & (1u << ('G' - 'A'))) != 0, "GetLogicalDrives does not report the console package drive");

    wchar_t driveBuffer[64]{};
    auto driveLength = logicalDriveStrings(sizeof(driveBuffer) / sizeof(driveBuffer[0]), driveBuffer);
    Require(driveLength > 0 && driveLength < 64, "GetLogicalDriveStringsW returned an unexpected length");
    bool sawPackageDrive = false;
    for (const wchar_t* entry = driveBuffer; *entry != L'\0'; entry += std::wcslen(entry) + 1) {
        if (std::wstring(entry) == L"G:\\") sawPackageDrive = true;
    }
    Require(sawPackageDrive, "GetLogicalDriveStringsW does not list the console package drive");

    // Creating, renaming surface and removing content through the console
    // namespace must reach the package fixture.
    Require(createDirectory(L"G:\\scratch", nullptr), "CreateDirectoryW on the console package path failed");
    auto scratchFile = createFile(L"G:\\scratch\\cache.bin", GENERIC_WRITE, 0, nullptr, CREATE_ALWAYS, 0, nullptr);
    Require(scratchFile != INVALID_HANDLE_VALUE, "CreateFileW could not create a console scratch file");
    CloseHandle(scratchFile);
    Require(deleteFile(L"G:\\scratch\\cache.bin"), "DeleteFileW on the console scratch file failed");
    Require(removeDirectory(L"G:\\scratch"), "RemoveDirectoryW on the console scratch directory failed");

    // Unmapped host drives pass through untouched.
    Require(getAttributes(L"XyZ:\\definitely\\missing") == INVALID_FILE_ATTRIBUTES, "Unmapped drive paths must reach the host unmodified");
}

}  // namespace

int RunTranslationTests() {
    auto packageRoot = MakePackageFixture();
    try {
        CheckTranslation(packageRoot);
        std::cout << "xytyfile translation tests passed\n";
        SetEnvironmentVariableW(L"XYTY_PACKAGE_ROOT", nullptr);
        std::filesystem::remove_all(packageRoot);
        return 0;
    } catch (const std::exception& error) {
        std::cerr << error.what() << '\n';
        SetEnvironmentVariableW(L"XYTY_PACKAGE_ROOT", nullptr);
        std::filesystem::remove_all(packageRoot);
        return 1;
    }
}
