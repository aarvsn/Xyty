#pragma once

#include <xyty/shader/GraphicsArtifact.hpp>

namespace Xyty::Graphics {
std::vector<std::byte> ReadPreparedArtifact(const std::string& name, const char* role);
Shader::GraphicsArtifact LoadPreparedGraphics(const Shader::GraphicsArtifactKey& expected);
}
