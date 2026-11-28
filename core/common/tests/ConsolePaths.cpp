#include <xyty/ConsolePaths.hpp>

#include <stdexcept>
#include <string>
#include <string_view>
#include <vector>

namespace {

using Xyty::Paths::DriveMapping;

template<class CharT>
std::basic_string<CharT> Make(std::string_view value) {
    return std::basic_string<CharT>(value.begin(), value.end());
}

// Narrows a translated result back to a comparable narrow string; the test
// data is ASCII, so the conversion is lossless for both character types.
template<class CharT>
std::string Narrow(const std::basic_string<CharT>& value) {
    std::string narrowed;
    narrowed.reserve(value.size());
    for (const CharT character : value) narrowed.push_back(static_cast<char>(character));
    return narrowed;
}

void Require(bool condition, const char* message) {
    if (!condition) throw std::runtime_error(message);
}

template<class CharT>
void CheckTranslation() {
    std::vector<DriveMapping<CharT>> mappings{
        {CharT{'G'}, Make<CharT>("C:\\Games\\Package")},
        {CharT{'D'}, Make<CharT>("E:\\Scratch")},
    };

    auto translate = [&](std::string_view path) {
        auto input = Make<CharT>(path);
        auto result = Xyty::Paths::TranslateConsolePath(std::basic_string_view<CharT>(input), std::span<const DriveMapping<CharT>>(mappings));
        return result ? Narrow(*result) : std::string();
    };

    Require(translate("G:\\data\\movie.bk2") == "C:\\Games\\Package\\data\\movie.bk2", "package path was not translated");
    Require(translate("g:\\lower\\case") == "C:\\Games\\Package\\lower\\case", "drive letters must match case-insensitively");
    Require(translate("G:") == "C:\\Games\\Package", "bare drive letter must translate to the package root");
    Require(translate("D:\\temp\\cache.bin") == "E:\\Scratch\\temp\\cache.bin", "secondary drive was not translated");
    Require(translate("\\\\?\\G:\\data\\movie.bk2") == "\\\\?\\C:\\Games\\Package\\data\\movie.bk2", "extended Win32 path was not translated");
    Require(translate("\\??\\G:\\data\\movie.bk2") == "\\??\\C:\\Games\\Package\\data\\movie.bk2", "NT object path was not translated");
    Require(translate("G:relative.bin") == "C:\\Games\\Packagerelative.bin", "drive-relative form keeps the remainder verbatim");

    Require(translate("C:\\Windows\\notepad.exe").empty(), "unmapped host drive must pass through");
    Require(translate("relative.bin").empty(), "relative path must pass through");
    Require(translate("\\\\server\\share\\file").empty(), "UNC path must pass through");
    Require(translate("\\Device\\Harddisk0\\file").empty(), "device path without drive letter must pass through");
    Require(translate("GG:\\file").empty(), "second character must be a colon");
    Require(translate("").empty(), "empty path must pass through");
}

template<class CharT>
void CheckReverseTranslation() {
    DriveMapping<CharT> mapping{CharT{'G'}, Make<CharT>("C:\\Games\\Package")};

    auto reverse = [&](std::string_view path) {
        auto input = Make<CharT>(path);
        auto result = Xyty::Paths::ReverseTranslateConsolePath(std::basic_string_view<CharT>(input), mapping);
        return result ? Narrow(*result) : std::string();
    };

    Require(reverse("C:\\Games\\Package\\data\\movie.bk2") == "G:\\data\\movie.bk2", "package path was not reversed");
    Require(reverse("c:\\games\\package\\save.dat") == "G:\\save.dat", "host root must match case-insensitively");
    Require(reverse("C:\\Games\\Package") == "G:", "package root maps to the bare drive");
    Require(reverse("\\\\?\\C:\\Games\\Package\\a") == "G:\\a", "extended prefix is dropped when reversing");
    Require(reverse("C:\\Games\\Other\\a").empty(), "paths outside the package root pass through");
    Require(reverse("C:\\Games\\PackageExtra\\a").empty(), "a name-prefix sibling of the root is not inside the root");
    Require(reverse("C:\\Games").empty(), "prefix of the root is not the root");
}

}  // namespace

void CheckConsolePaths() {
    CheckTranslation<char>();
    CheckTranslation<wchar_t>();
    CheckReverseTranslation<char>();
    CheckReverseTranslation<wchar_t>();
}
