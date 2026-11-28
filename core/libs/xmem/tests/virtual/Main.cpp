#include "Tests.hpp"

#include <iostream>

int main() {
    try {
        Xyty::Tests::CheckQuery();
        Xyty::Tests::CheckVirtualAllocation();
        Xyty::Tests::CheckAddressRanges();
        Xyty::Tests::CheckVirtualValidation();
        Xyty::Tests::CheckStatistics();
        Xyty::Tests::CheckStackStatistics();
        Xyty::Tests::CheckTransfer();
        return 0;
    } catch (const std::exception& error) {
        std::cerr << error.what() << '\n';
        return 1;
    }
}
