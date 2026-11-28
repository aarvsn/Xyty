#include "Output.hpp"
#include <xyty/Unimplemented.hpp>

Xyty::Graphics::DxgiOutput::DxgiOutput(DxgiAdapter* adapter, ComOwner<IDXGIOutput1> native) : DxgiObject(std::move(native)), adapter(adapter) { adapter->AddRef(); }
Xyty::Graphics::DxgiOutput::~DxgiOutput() { adapter->Release(); }

HRESULT Xyty::Graphics::DxgiOutput::GetParent(REFIID interfaceId, void** parent) { return adapter->QueryInterface(interfaceId, parent); }

HRESULT Xyty::Graphics::DxgiOutput::GetDesc(DXGI_OUTPUT_DESC* description) {
    if (!description) throw std::invalid_argument("DXGI output description is null");
    return check(host->GetDesc(description));
}

HRESULT Xyty::Graphics::DxgiOutput::WaitForVBlank() { return check(host->WaitForVBlank()); }
HRESULT Xyty::Graphics::DxgiOutput::GetDisplayModeList(DXGI_FORMAT, UINT, UINT*, DXGI_MODE_DESC*) { XYTY_NOT_IMPLEMENTED(); }
HRESULT Xyty::Graphics::DxgiOutput::FindClosestMatchingMode(const DXGI_MODE_DESC*, DXGI_MODE_DESC*, IUnknown*) { XYTY_NOT_IMPLEMENTED(); }
HRESULT Xyty::Graphics::DxgiOutput::TakeOwnership(IUnknown*, BOOL) { XYTY_NOT_IMPLEMENTED(); }
void Xyty::Graphics::DxgiOutput::ReleaseOwnership() { XYTY_NOT_IMPLEMENTED(); }
HRESULT Xyty::Graphics::DxgiOutput::GetGammaControlCapabilities(DXGI_GAMMA_CONTROL_CAPABILITIES*) { XYTY_NOT_IMPLEMENTED(); }
HRESULT Xyty::Graphics::DxgiOutput::SetGammaControl(const DXGI_GAMMA_CONTROL*) { XYTY_NOT_IMPLEMENTED(); }
HRESULT Xyty::Graphics::DxgiOutput::GetGammaControl(DXGI_GAMMA_CONTROL*) { XYTY_NOT_IMPLEMENTED(); }
HRESULT Xyty::Graphics::DxgiOutput::SetDisplaySurface(IDXGISurface*) { XYTY_NOT_IMPLEMENTED(); }
HRESULT Xyty::Graphics::DxgiOutput::GetDisplaySurfaceData(IDXGISurface*) { XYTY_NOT_IMPLEMENTED(); }
HRESULT Xyty::Graphics::DxgiOutput::GetFrameStatistics(DXGI_FRAME_STATISTICS*) { XYTY_NOT_IMPLEMENTED(); }
void Xyty::Graphics::DxgiOutput::Unsupported19() { XYTY_NOT_IMPLEMENTED(); }
void Xyty::Graphics::DxgiOutput::Unsupported20() { XYTY_NOT_IMPLEMENTED(); }
