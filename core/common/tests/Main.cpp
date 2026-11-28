#include <cstdint>
#include <iostream>
#include <stdexcept>

void CheckConsolePaths();
void CheckExecutableMemoryHost();

int main() {
    try {
        CheckConsolePaths();
        CheckExecutableMemoryHost();
        return 0;
    } catch (const std::exception& error) {
        std::cerr << error.what() << '\n';
        return 1;
    }
}
