#include "Tests.hpp"
#include <iostream>

int main() {
    try {
        Xyty::Relinker::Tests::CheckWriteback();
        Xyty::Relinker::Tests::CheckExecution();
        Xyty::Relinker::Tests::CheckImages();
        Xyty::Relinker::Tests::CheckCpu();
        Xyty::Relinker::Tests::CheckControlFlow();
        Xyty::Relinker::Tests::CheckInsert();
        Xyty::Relinker::Tests::CheckPatching();
        Xyty::Relinker::Tests::CheckExtract();
        Xyty::Relinker::Tests::CheckImportRedirection();
        return 0;
    } catch (const std::exception& error) {
        std::cerr << error.what() << '\n';
        return 1;
    }
}
