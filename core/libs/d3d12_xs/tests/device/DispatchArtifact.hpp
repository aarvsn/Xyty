#pragma once

#include "Tests.hpp"
#include <xyty/shader/Artifact.hpp>

namespace Xyty::Graphics::Tests {
struct DispatchArtifact {
    std::vector<std::byte> source;
    Shader::ComputeArtifact artifact;
};
DispatchArtifact MakeDispatchArtifact(bool external = false);
}
