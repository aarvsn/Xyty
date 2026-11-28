#include "Tests.hpp"

#include <iostream>

int main() {
    try {
        Xyty::Tests::CheckStatisticsLifetime();
        Xyty::Tests::CheckStatisticsMemory();
        Xyty::Tests::CheckStatisticsFile();
        Xyty::Tests::CheckStatisticsFence();
        Xyty::Tests::CheckStatisticsConcurrency();
        return 0;
    } catch (const std::exception& error) {
        std::cerr << error.what() << '\n';
        return 1;
    }
}
