#include "Device.hpp"

HRESULT Xyty::Graphics::Device::GetDeviceRemovedReason(Device* self) {
    auto result = self->host->GetDeviceRemovedReason();
    CheckGraphicsResult(result, "ID3D12Device::GetDeviceRemovedReason");
    return result;
}

LUID Xyty::Graphics::Device::GetAdapterLuid(Device* self) { return self->host->GetAdapterLuid(); }
