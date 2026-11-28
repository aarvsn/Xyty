#include "Cache.hpp"

Xyty::Shader::GraphicsArtifact Xyty::Graphics::LoadPreparedGraphics(const Shader::GraphicsArtifactKey& expected) {
    auto name = Shader::DigestName(Shader::HashGraphicsArtifactKey(expected)) + ".abxg";
    auto bytes = ReadPreparedArtifact(name, "Prepared graphics shader");
    return Shader::DecodeGraphicsArtifact(bytes, expected);
}
