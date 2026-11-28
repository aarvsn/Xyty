#include "Tests.hpp"

#include <iostream>

int main() {
    try {
        Xyty::Tests::CheckTrackedMemory();
        Xyty::Tests::CheckStaging();
        Xyty::Tests::CheckZlibDecoder();
        Xyty::Tests::CheckZlibStream();
        Xyty::Tests::CheckCompressedMemory();
        Xyty::Tests::CheckCompressedFile();
        return 0;
    } catch (const std::exception& error) {
        std::cerr << error.what() << '\n';
        return 1;
    }
}
