#pragma once

// Windows-side console path mapping for the xytyfile system library.
//
// The portable string rewriting lives in <xyty/ConsolePaths.hpp>. This header
// owns the mapping table itself: which console drive maps to which host
// directory. The mapping is configured once per process from the environment
// and the location of the executable that loads the library:
//
//   XYTY_PACKAGE_ROOT  Overrides the package root (the directory that the
//                      console drive `G:` maps to). Defaults to the directory
//                      of the main executable.
//   XYTY_DRIVE_<L>     Maps the console drive letter <L> (A-Z) to a host
//                      directory, adding or replacing a mapping. `G:` can be
//                      replaced this way as well.

#include <xyty/ConsolePaths.hpp>
#include <xyty/platform/Windows.hpp>

#include <string>
#include <string_view>
#include <vector>

namespace Xyty::FileLibrary {

class PathTranslator {
public:
    PathTranslator(const PathTranslator&) = delete;
    PathTranslator& operator=(const PathTranslator&) = delete;

    // Process-wide instance; the mapping is built on first use from the
    // environment and the main executable location.
    static const PathTranslator& Get();

    // Returns the translated host path, or the input unchanged when it does
    // not address a mapped console drive.
    std::wstring Translate(const wchar_t* path) const;
    std::string Translate(const char* path) const;

    // Returns the console view of a host path located under a mapped host
    // directory, or the input unchanged otherwise.
    std::wstring ReverseTranslate(const wchar_t* path) const;

    // Console drive view reported by GetLogicalDrives and
    // GetLogicalDriveStrings: a bit mask and the double-NUL terminated drive
    // root strings ("G:\\\0...\0\0" content, without the final terminator).
    DWORD LogicalDrives() const { return driveMask; }
    const std::wstring& LogicalDriveStrings() const { return driveStrings; }
    const std::string& LogicalDriveStringsAnsi() const { return driveStringsAnsi; }

private:
    PathTranslator();

    static std::wstring PackageRoot();

    std::vector<Paths::DriveMapping<wchar_t>> wide;
    std::vector<Paths::DriveMapping<char>> narrow;
    DWORD driveMask = 0;
    std::wstring driveStrings;
    std::string driveStringsAnsi;
};

// RAII helper that translates a path argument while preserving nullptr
// inputs for APIs where null is meaningful (SearchPathW, ReplaceFileW).
class TranslatedPath {
public:
    explicit TranslatedPath(const wchar_t* path) {
        if (path != nullptr) {
            storage = PathTranslator::Get().Translate(path);
            value = storage.c_str();
        }
    }
    operator const wchar_t*() const noexcept { return value; }

private:
    std::wstring storage;
    const wchar_t* value = nullptr;
};

class TranslatedAnsiPath {
public:
    explicit TranslatedAnsiPath(const char* path) {
        if (path != nullptr) {
            storage = PathTranslator::Get().Translate(path);
            value = storage.c_str();
        }
    }
    operator const char*() const noexcept { return value; }

private:
    std::string storage;
    const char* value = nullptr;
};

}  // namespace Xyty::FileLibrary
