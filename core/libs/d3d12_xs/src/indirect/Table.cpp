#include "Signature.hpp"
#include "../object/Table.hpp"

const Xyty::Graphics::ObjectTable& Xyty::Graphics::GetCommandSignatureTable() {
    return GetObjectTable<CommandSignature>();
}
