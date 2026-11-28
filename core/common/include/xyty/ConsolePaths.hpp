#ifndef XYTY_CONSOLE_PATHS_HPP
#define XYTY_CONSOLE_PATHS_HPP

// Console path translation.
//
// Xbox Series X|S executables address their package and scratch volumes
// through console drive letters; the package root is `G:\` on the console
// file system. Host machines have no such drive, so unmodified executables
// fail on their first package access (for example a GetFileAttributesW call
// on `G:\<file>`).
//
// The portable functions below implement the string rewriting itself. They
// are templated over the character type so the same logic serves the Windows
// runtime (wchar_t) and host tooling and tests on Linux (char, char16_t).
// The Windows-side mapping table - which drive maps to which host directory
// - lives in the xytyfile system library (core/libs/xytyfile).

#include <cstddef>
#include <optional>
#include <span>
#include <string>
#include <string_view>

namespace Xyty::Paths {

template<class CharT>
struct DriveMapping {
    CharT drive = CharT{'G'};
    // Owned storage: mapping tables outlive the call sites that build them,
    // and a view here is too easy to dangle on a temporary.
    std::basic_string<CharT> hostPath;
};

namespace Detail {

template<class CharT>
constexpr CharT Upper(CharT value) {
    return value >= CharT{'a'} && value <= CharT{'z'} ? static_cast<CharT>(value - (CharT{'a'} - CharT{'A'})) : value;
}

template<class CharT>
constexpr bool IsLetter(CharT value) {
    return (value >= CharT{'A'} && value <= CharT{'Z'}) || (value >= CharT{'a'} && value <= CharT{'z'});
}

template<class CharT>
constexpr bool EqualsIgnoreCase(std::basic_string_view<CharT> left, std::basic_string_view<CharT> right) {
    if (left.size() != right.size()) return false;
    for (std::size_t index = 0; index < left.size(); ++index) {
        if (Upper(left[index]) != Upper(right[index])) return false;
    }
    return true;
}

// The `\\?\` Win32 device prefix and the `\??\` NT object prefix both admit
// a drive-letter path behind them.
template<class CharT>
struct DevicePrefixStorage {
    static constexpr CharT win32[] = {CharT{'\\'}, CharT{'\\'}, CharT{'?'}, CharT{'\\'}};
    static constexpr CharT nt[] = {CharT{'\\'}, CharT{'?'}, CharT{'?'}, CharT{'\\'}};
};

template<class CharT>
constexpr std::basic_string_view<CharT> Win32DevicePrefix() {
    return {DevicePrefixStorage<CharT>::win32, 4};
}

template<class CharT>
constexpr std::basic_string_view<CharT> NtDevicePrefix() {
    return {DevicePrefixStorage<CharT>::nt, 4};
}

template<class CharT>
constexpr std::size_t DevicePrefixLength(std::basic_string_view<CharT> path) {
    if (path.size() >= 4) {
        if (EqualsIgnoreCase(path.substr(0, 4), Win32DevicePrefix<CharT>())) return 4;
        if (EqualsIgnoreCase(path.substr(0, 4), NtDevicePrefix<CharT>())) return 4;
    }
    return 0;
}

}  // namespace Detail

// Returns the mapping whose drive letter `path` addresses, in either the
// plain `X:` form or behind the `\\?\` / `\??\` extended prefixes, or nullptr
// when the path does not address a mapped console drive.
template<class CharT>
const DriveMapping<CharT>* FindConsoleDrive(std::basic_string_view<CharT> path, std::span<const DriveMapping<CharT>> mappings) {
    auto prefix = Detail::DevicePrefixLength(path);
    if (path.size() < prefix + 2) return nullptr;
    if (!Detail::IsLetter(path[prefix]) || path[prefix + 1] != CharT{':'}) return nullptr;
    for (const auto& mapping : mappings) {
        if (Detail::Upper(mapping.drive) == Detail::Upper(path[prefix])) return &mapping;
    }
    return nullptr;
}

// Rewrites `path` from a console path to a host path when it starts with a
// mapped console drive. The remainder of the path is preserved verbatim,
// including its separators; the host path is used as-is and therefore must
// not end with a separator. Returns std::nullopt when the path does not
// address a mapped console drive.
template<class CharT>
std::optional<std::basic_string<CharT>> TranslateConsolePath(std::basic_string_view<CharT> path, std::span<const DriveMapping<CharT>> mappings) {
    auto* mapping = FindConsoleDrive(path, mappings);
    if (mapping == nullptr) return std::nullopt;
    auto prefix = Detail::DevicePrefixLength(path);
    std::basic_string<CharT> result(path.substr(0, prefix));
    result += mapping->hostPath;
    if (path.size() > prefix + 2) result += path.substr(prefix + 2);
    return result;
}

// Rewrites `hostPath` back into the console view when it is located under
// `mapping.hostPath`; used by functions that hand paths back to the
// executable, such as GetFinalPathNameByHandleW. A leading `\\?\` prefix on
// the host path is dropped: console executables expect plain drive paths.
template<class CharT>
std::optional<std::basic_string<CharT>> ReverseTranslateConsolePath(std::basic_string_view<CharT> hostPath, const DriveMapping<CharT>& mapping) {
    auto prefix = Detail::DevicePrefixLength(hostPath);
    auto body = hostPath.substr(prefix);
    std::basic_string_view<CharT> root(mapping.hostPath);
    while (!root.empty() && root.back() == CharT{'\\'}) root.remove_suffix(1);
    if (body.size() < root.size() || !Detail::EqualsIgnoreCase(body.substr(0, root.size()), root)) return std::nullopt;
    std::basic_string<CharT> result;
    result += Detail::Upper(mapping.drive);
    result += CharT{':'};
    if (body.size() > root.size()) {
        auto remainder = body.substr(root.size());
        // A remainder without a leading separator is a sibling directory
        // that merely shares a name prefix with the root, not content inside
        // the mapped directory.
        if (remainder.front() != CharT{'\\'} && remainder.front() != CharT{'/'}) return std::nullopt;
        result += remainder;
    }
    return result;
}

}  // namespace Xyty::Paths

#endif
