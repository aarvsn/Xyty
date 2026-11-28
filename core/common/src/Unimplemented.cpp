#include <xyty/Unimplemented.hpp>

#include <stdexcept>
#include <string>

[[noreturn]] void Xyty::NotImplemented(const char* libraryName, const char* functionName) {
    throw std::runtime_error(std::string(libraryName) + "!" + functionName + " is not implemented");
}
