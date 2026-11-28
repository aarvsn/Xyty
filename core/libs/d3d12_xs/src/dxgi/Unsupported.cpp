#include "Device.hpp"
#include <xyty/Unimplemented.hpp>

HRESULT Xyty::Graphics::DxgiDevice::CreateSurface(const DXGI_SURFACE_DESC*, UINT, DXGI_USAGE, const DXGI_SHARED_RESOURCE*, IDXGISurface**) { XYTY_NOT_IMPLEMENTED(); }
HRESULT Xyty::Graphics::DxgiDevice::QueryResourceResidency(IUnknown* const*, DXGI_RESIDENCY*, UINT) { XYTY_NOT_IMPLEMENTED(); }
HRESULT Xyty::Graphics::DxgiDevice::SetGPUThreadPriority(INT) { XYTY_NOT_IMPLEMENTED(); }
HRESULT Xyty::Graphics::DxgiDevice::GetGPUThreadPriority(INT*) { XYTY_NOT_IMPLEMENTED(); }
