#include "Tests.hpp"

#include <iostream>

int main() {
    try {
        Xyty::Tests::CheckRequestPadding();
        Xyty::Tests::CheckPhysicalCopies();
        Xyty::Tests::CheckPhysicalMemoryDecode();
        Xyty::Tests::CheckPhysicalFileRead();
        Xyty::Tests::CheckPhysicalOverlaps();
        Xyty::Tests::CheckDisjointSharedPage();
        Xyty::Tests::CheckPhysicalLifetime();
        Xyty::Tests::CheckPhysicalCancellation();
        Xyty::Tests::CheckPhysicalFailure();
        return 0;
    } catch (const std::exception& error) {
        std::cerr << error.what() << '\n';
        return 1;
    }
}
