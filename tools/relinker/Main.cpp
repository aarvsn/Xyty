#include <xyty/relinker/Relink.hpp>
#include <xyty/Version.hpp>
#include <filesystem>
#include <fstream>
#include <iostream>
#include <string_view>

namespace {

// Console executables import their file APIs from the api-ms-win-core-file*
// API sets. Windows resolves API set names against the host, so a library
// placed beside the executable cannot serve them. The relinker therefore
// rewrites those import names to xytyfile.dll, the Xyty file translation
// library, which maps console drives such as the package root `G:\` to host
// directories before delegating to the real Windows file functions.
constexpr std::string_view FileImportPrefix = "api-ms-win-core-file";
constexpr std::string_view FileImportLibrary = "xytyfile.dll";

}  // namespace

int main(int argc, char** argv) {
    try {
        bool forceWriteback = false, redirectFileImports = true;
        std::span<char*> arguments(argv + 1, argv + argc);
        while (!arguments.empty() && std::string_view(arguments.front()).starts_with("--")) {
            auto option = std::string_view(arguments.front());
            if (option == "--clflush") forceWriteback = true;
            else if (option == "--no-file-redirects") redirectFileImports = false;
            else throw std::invalid_argument("Unknown option: " + std::string(option));
            arguments = arguments.subspan(1);
        }
        if (arguments.size() != 2) {
            throw std::invalid_argument("Usage: xyty_relink [--clflush] [--no-file-redirects] <input.exe> <output.exe>");
        }
        std::filesystem::path inputPath(arguments[0]), outputPath(arguments[1]);
        if (std::filesystem::exists(outputPath) && std::filesystem::equivalent(inputPath, outputPath)) throw std::invalid_argument("Relinker output must differ from its input");
        std::ifstream input(inputPath, std::ios::binary | std::ios::ate);
        if (!input) throw std::runtime_error("Cannot open relinker input");
        auto length = input.tellg();
        if (length < 0) throw std::runtime_error("Cannot determine relinker input size");
        std::vector<std::byte> bytes(static_cast<std::size_t>(length));
        input.seekg(0);
        if (!input.read(reinterpret_cast<char*>(bytes.data()), static_cast<std::streamsize>(bytes.size()))) throw std::runtime_error("Cannot read relinker input");
        Xyty::Relinker::Image image(std::move(bytes));
        Xyty::Relinker::Cpu cpu(Xyty::Relinker::CpuState::Detect());
        auto result = Xyty::Relinker::Relink(image, cpu, forceWriteback);
        std::size_t redirectedImports = 0;
        if (redirectFileImports) redirectedImports = image.RedirectImportDlls(FileImportPrefix, FileImportLibrary);
        std::ofstream output(outputPath, std::ios::binary | std::ios::trunc);
        if (!output) throw std::runtime_error("Cannot open relinker output");
        auto data = image.GetBytes();
        output.write(reinterpret_cast<const char*>(data.data()), static_cast<std::streamsize>(data.size()));
        output.close();
        if (!output) throw std::runtime_error("Cannot write relinker output");
        std::cout << "xyty_relink " << XYTY_VERSION_STRING << ": decoded " << result.instructionCount << " instructions; lowered "
                  << result.writebackAddresses.size() << " CLWB, " << result.insertAddresses.size() << " INSERTQ, " << result.extractAddresses.size() << " EXTRQ instructions\n";
        std::cout << "Redirected " << redirectedImports << " file API import descriptor(s) to " << FileImportLibrary << '\n';
        for (auto address : result.writebackAddresses) std::cout << "CLFLUSH RVA 0x" << std::hex << address << '\n';
        for (auto address : result.insertAddresses) std::cout << "SSE2 INSERTQ RVA 0x" << std::hex << address << '\n';
        for (auto address : result.extractAddresses) std::cout << "SSE2 EXTRQ RVA 0x" << std::hex << address << '\n';
        return 0;
    } catch (const std::exception& error) {
        std::cerr << error.what() << '\n';
        return 1;
    }
}
