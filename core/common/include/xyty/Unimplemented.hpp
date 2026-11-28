#ifndef XYTY_UNIMPLEMENTED_HPP
#define XYTY_UNIMPLEMENTED_HPP

namespace Xyty {

[[noreturn]] void NotImplemented(const char* libraryName, const char* functionName);

}

#define XYTY_NOT_IMPLEMENTED() ::Xyty::NotImplemented(XYTY_LIBRARY_NAME, __func__)

#endif
