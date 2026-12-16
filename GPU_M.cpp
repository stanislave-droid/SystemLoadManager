#include "GPU_M.h"

void GPU_M::GetGPUsInfo()
{
	ComPtr<IDXGIFactory4> factory;

	if (FAILED(CreateDXGIFactory2(0,IID_PPV_ARGS(&factory)))) {
		cerr << "Error acquired during creating factory for gpus!" << endl;
		return;
	}

	ComPtr<IDXGIAdapter1> adapter;
	ComPtr<IDXGIFactory6> factory6;

	if (SUCCEEDED(factory.As(&factory6))) {
		factory6->EnumAdapterByGpuPreference(
			0, 
			DXGI_GPU_PREFERENCE_HIGH_PERFORMANCE , 
			IID_PPV_ARGS(&adapter)
		);
	}
	else {
		factory->EnumAdapters1(0, &adapter);
	}
	
	DXGI_ADAPTER_DESC1 desc;
	adapter->GetDesc1(&desc);

	if (desc.Flags & (DXGI_ADAPTER_FLAG_SOFTWARE | DXGI_ADAPTER_FLAG_REMOTE)) return;

	GPU gpu;
	gpu.Name = WcharToString(desc.Description);
	gpu.Vendor = static_cast<GPUType>(desc.VendorId);
	gpu.LUID = desc.AdapterLuid;
	gpu.VRAM = ToMB(static_cast<double>(desc.DedicatedVideoMemory));
	gpu.SharedRam = ToMB(static_cast<double>(desc.SharedSystemMemory));

	GPUs.push_back(gpu);
	
}
