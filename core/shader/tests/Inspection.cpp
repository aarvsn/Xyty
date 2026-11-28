#include <xyty/shader/Inspection.hpp>
#include <xyty/graphics/container/View.hpp>
#include <xyty/ExceptionTest.hpp>
#include "Fixtures.hpp"
#include <array>

int main() {
    return Xyty::Tests::Run([] {
        using namespace Fixtures;
        using namespace Xyty::Graphics::Container;
        Reject<std::invalid_argument>([] { Xyty::Shader::InspectDxil({}); });
        auto empty = BuildDxbc({});
        Reject<std::invalid_argument>([&] { Xyty::Shader::InspectDxil(empty); });
        auto invalid = MakeProgram();
        auto container = BuildDxbc(std::array<Part, 1>{{{0x4C495844, invalid}}});
        Reject<std::runtime_error>([&] { Xyty::Shader::InspectDxil(container); });
        Reject<std::runtime_error>([&] { Xyty::Shader::InspectDxil(container); });
    });
}
