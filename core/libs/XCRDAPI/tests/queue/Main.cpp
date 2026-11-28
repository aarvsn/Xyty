#include "Tests.hpp"

#include <iostream>

int main() {
    try {
        Xyty::Tests::CheckMemoryQueue();
        Xyty::Tests::CheckCancellation();
        Xyty::Tests::CheckQueueLimits();
        Xyty::Tests::CheckQueueInformation();
        Xyty::Tests::CheckQueueErrors();
        Xyty::Tests::CheckFileQueue();
        return 0;
    } catch (const std::exception& error) {
        std::cerr << error.what() << '\n';
        return 1;
    }
}
