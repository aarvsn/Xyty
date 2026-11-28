#include "Fixture.hpp"
#include <xyty/ExceptionTest.hpp>
#include <xyty/vulkan/Context.hpp>

int main() {
    return Xyty::Tests::Run([] {
        Xyty::Vulkan::Context context(0);
        StructuredTests::CheckBranches(context);
        StructuredTests::CheckLoop(context);
        StructuredTests::CheckTyped(context);
        StructuredTests::CheckExits(context);
        StructuredTests::CheckClones(context);
        StructuredTests::CheckFloatLoop(context);
    });
}
