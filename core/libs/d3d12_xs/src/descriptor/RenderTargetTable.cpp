#include "RenderTarget.hpp"
#include <string>
#include <utility>

namespace {
std::uint32_t GetType(void*) { return 0; }

template<std::size_t TSlot>
[[noreturn]] void Unsupported(void*, ...) {
    throw std::runtime_error(std::string(XYTY_LIBRARY_NAME) + "!Render target descriptor method " + std::to_string(TSlot) + " is not implemented");
}

template<std::size_t... TSlots>
Xyty::Graphics::ObjectTable MakeTable(std::index_sequence<TSlots...>) {
    using namespace Xyty::Graphics;
    ObjectTable table{MethodAddress(&Unsupported<TSlots>)...};
    table[0] = MethodAddress(&GetType);
    return table;
}
}

const Xyty::Graphics::ObjectTable& Xyty::Graphics::GetRenderTargetTable() {
    static const auto table = MakeTable(std::make_index_sequence<std::tuple_size_v<ObjectTable>>{});
    return table;
}
