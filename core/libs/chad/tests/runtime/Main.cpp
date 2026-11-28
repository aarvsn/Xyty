#include "Tests.hpp"

#include <iostream>

int main() {
    try {
        Xyty::Tests::CheckClientLimits();
        Xyty::Tests::CheckFftStreams();
        Xyty::Tests::CheckConvolutionStream();
        Xyty::Tests::CheckConcurrentStreams();
        return 0;
    } catch (const std::exception& error) {
        std::cerr << error.what() << '\n';
        return 1;
    }
}
