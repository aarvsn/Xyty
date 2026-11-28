#include "Paths.hpp"

#include <filesystem>

namespace {

std::wstring ReadEnvironment(const wchar_t* name) {
    auto length = GetEnvironmentVariableW(name, nullptr, 0);
    if (length == 0) return {};
    std::wstring value(length, L'\0');
    auto written = GetEnvironmentVariableW(name, value.data(), static_cast<DWORD>(value.size()));
    if (written == 0) return {};
    value.resize(written);
    return value;
}

}  // namespace

namespace Xyty::FileLibrary {

const PathTranslator& PathTranslator::Get() {
    static const PathTranslator translator;
    return translator;
}

std::wstring PathTranslator::PackageRoot() {
    auto configured = ReadEnvironment(L"XYTY_PACKAGE_ROOT");
    if (!configured.empty()) return configured;
    // The package root is the directory of the main executable: the console
    // executable ships inside its package, while the Xyty system libraries
    // are resolved through the PATH search order.
    std::wstring module(MAX_PATH, L'\0');
    for (;;) {
        auto length = GetModuleFileNameW(nullptr, module.data(), static_cast<DWORD>(module.size()));
        if (length == 0) throw std::runtime_error("Cannot locate the main executable for the package root");
        if (length < module.size() - 1) {
            module.resize(length);
            break;
        }
        module.resize(module.size() * 2);
    }
    return std::filesystem::path(std::move(module)).parent_path().wstring();
}

PathTranslator::PathTranslator() {
    auto install = [&](wchar_t drive, std::wstring hostPath) {
        while (!hostPath.empty() && (hostPath.back() == L'\\' || hostPath.back() == L'/')) hostPath.pop_back();
        if (hostPath.empty()) return;
        for (auto& mapping : wide) {
            if (Paths::Detail::Upper(mapping.drive) == Paths::Detail::Upper(drive)) {
                mapping.hostPath = hostPath;
                return;
            }
        }
        wide.push_back({drive, hostPath});
    };
    // `G:` is the console package root drive; it always maps to the package
    // root unless the environment replaces it.
    install(L'G', PackageRoot());
    // Additional or replacement console drives, `XYTY_DRIVE_<A..Z>`.
    for (wchar_t drive = L'A'; drive <= L'Z'; ++drive) {
        auto name = std::wstring(L"XYTY_DRIVE_") + drive;
        auto configured = ReadEnvironment(name.c_str());
        if (!configured.empty()) install(drive, std::move(configured));
    }

    driveMask = 0;
    driveStrings.clear();
    driveStringsAnsi.clear();
    for (const auto& mapping : wide) {
        auto drive = Paths::Detail::Upper(mapping.drive);
        auto index = static_cast<unsigned>(drive) - 'A';
        driveMask |= 1u << index;
        driveStrings += std::wstring(1, drive) + L":\\";
        driveStrings += L'\0';
        // The ANSI view mirrors the wide view with the active code page; a
        // host root that cannot be represented narrows to a pass-through.
        auto root = std::wstring(1, drive) + L":\\";
        auto rootLength = WideCharToMultiByte(CP_ACP, 0, root.c_str(), static_cast<int>(root.size()), nullptr, 0, nullptr, nullptr);
        if (rootLength > 0) {
            std::string narrowRoot(static_cast<std::size_t>(rootLength), '\0');
            WideCharToMultiByte(CP_ACP, 0, root.c_str(), static_cast<int>(root.size()), narrowRoot.data(), rootLength, nullptr, nullptr);
            driveStringsAnsi += narrowRoot;
            driveStringsAnsi += '\0';
        }
        auto hostLength = WideCharToMultiByte(CP_ACP, 0, mapping.hostPath.data(), static_cast<int>(mapping.hostPath.size()), nullptr, 0, nullptr, nullptr);
        if (hostLength > 0) {
            std::string host(static_cast<std::size_t>(hostLength), '\0');
            WideCharToMultiByte(CP_ACP, 0, mapping.hostPath.data(), static_cast<int>(mapping.hostPath.size()), host.data(), hostLength, nullptr, nullptr);
            narrow.push_back({static_cast<char>(drive), host});
        }
    }
}

std::wstring PathTranslator::Translate(const wchar_t* path) const {
    if (path == nullptr) return {};
    auto translated = Paths::TranslateConsolePath(std::wstring_view(path), std::span<const Paths::DriveMapping<wchar_t>>(wide));
    return translated ? std::move(*translated) : std::wstring(path);
}

std::string PathTranslator::Translate(const char* path) const {
    if (path == nullptr) return {};
    auto translated = Paths::TranslateConsolePath(std::string_view(path), std::span<const Paths::DriveMapping<char>>(narrow));
    return translated ? std::move(*translated) : std::string(path);
}

std::wstring PathTranslator::ReverseTranslate(const wchar_t* path) const {
    if (path == nullptr) return {};
    for (const auto& mapping : wide) {
        auto translated = Paths::ReverseTranslateConsolePath(std::wstring_view(path), mapping);
        if (translated) return std::move(*translated);
    }
    return std::wstring(path);
}

}  // namespace Xyty::FileLibrary
