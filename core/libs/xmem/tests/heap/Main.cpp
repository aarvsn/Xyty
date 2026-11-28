#include "Tests.hpp"

#include <iostream>

int main() {
    try {
        Xyty::Tests::CheckDefaultHeap();
        Xyty::Tests::CheckGraphicsHeap();
        Xyty::Tests::CheckHeapErrors();
        Xyty::Tests::CheckHeapConcurrency();
        return 0;
    } catch (const std::exception& error) {
        std::cerr << error.what() << '\n';
        return 1;
    }
}
