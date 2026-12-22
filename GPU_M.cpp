#include "GPU_M.h"

void GPU_M::SetNewGPUDesc(DXGI_ADAPTER_DESC1 &desc)
{
	GPU gpu;

	gpu.Name = WcharToString(desc.Description);
	gpu.Vendor = static_cast<GPUType>(desc.VendorId);
	gpu.LUID = desc.AdapterLuid;
	gpu.VRAM = ToMB(static_cast<double>(desc.DedicatedVideoMemory));
	gpu.SharedRam = ToMB(static_cast<double>(desc.SharedSystemMemory));

	GPUs.push_back(gpu);
}

IDXGIFactory4* GPU_M::GetFactory()
{
	if (!Factory4 || !Factory4->IsCurrent()) {
		UINT flags = 0;
#if defined(_DEBUG)
		flags |= DXGI_CREATE_FACTORY_DEBUG;
#endif
		HRESULT hr = CreateDXGIFactory2(flags, IID_PPV_ARGS(&Factory4));

		if (FAILED(hr)) {
			cerr << "Error happened while creating a factory!" << endl;
			return nullptr;
		}
	}

	return Factory4.Get();
}

void GPU_M::LoadGPUS()
{
	ComPtr<IDXGIFactory4> factory4{ GetFactory() };
	ComPtr<IDXGIFactory6> factory6;

	ComPtr<IDXGIAdapter1> adapter;
	ComPtr<IDXGIAdapter1> lowAdapter;

	if (SUCCEEDED(factory4.As(&factory6))) {
		factory6->EnumAdapterByGpuPreference(
			0,
			DXGI_GPU_PREFERENCE_HIGH_PERFORMANCE,
			IID_PPV_ARGS(&adapter)
		);
		factory6->EnumAdapterByGpuPreference(
			0,
			DXGI_GPU_PREFERENCE_MINIMUM_POWER,
			IID_PPV_ARGS(&lowAdapter)
		);
	}
	else {
		factory4->EnumAdapters1(0, &adapter);
		factory4->EnumAdapters1(1, &lowAdapter);
	}

	DXGI_ADAPTER_DESC1 desc;
	DXGI_ADAPTER_DESC1 lowDesc;

	adapter->GetDesc1(&desc);
	lowAdapter->GetDesc1(&lowDesc);

	if (desc.Flags & (DXGI_ADAPTER_FLAG_SOFTWARE | DXGI_ADAPTER_FLAG_REMOTE)) return;
	if (lowDesc.Flags & (DXGI_ADAPTER_FLAG_SOFTWARE | DXGI_ADAPTER_FLAG_REMOTE)) return;

	if (desc.AdapterLuid.HighPart == lowDesc.AdapterLuid.HighPart ||
		desc.AdapterLuid.LowPart == lowDesc.AdapterLuid.LowPart) {
		SetNewGPUDesc(desc);
	}
	else {
		SetNewGPUDesc(desc);
		SetNewGPUDesc(lowDesc);
	}
}

wstring GPU_M::FormatLUIDForPDH(LUID luid)
{
	wchar_t buffer[64];
	swprintf_s(buffer, L"luid_0x%08X_0x%08X", luid.HighPart, luid.LowPart);
	return buffer;
}

wstring GPU_M::FindGPUMemoryInstance(GPU& gpu)
{
	DWORD counterListSize = 0;
	DWORD instanceListSize = 0;

	PdhEnumObjectItemsW(nullptr, nullptr, L"GPU Adapter Memory",
		nullptr, &counterListSize,
		nullptr, &instanceListSize,
		PERF_DETAIL_WIZARD, 0 
		);

	if (instanceListSize == 0) return L"";

	vector<wchar_t> instances(instanceListSize);
	vector<wchar_t> counters(counterListSize);

	if (PdhEnumObjectItemsW(nullptr, nullptr, L"GPU Adapter Memory",
		counters.data(), &counterListSize,
		instances.data(), &instanceListSize,
		PERF_DETAIL_WIZARD, 0) != ERROR_SUCCESS) {
		return L"";
	}

	wstring targetSubStr = FormatLUIDForPDH(gpu.LUID);

	for (const wchar_t* instan = instances.data(); instan != L"\0"; instan += wcslen(instan) + 1) {
		wstring name(instan);
		if (name.find(targetSubStr) != wstring::npos) {
			return name;
		}
	}

	return L"";
}

void GPU_M::GetGPUsInfo()
{
	GPUs.clear();
	LoadGPUS();
}

void GPU_M::GetGPUVRAMLoad(GPU& gpu)
{
	wstring instance = FindGPUMemoryInstance(gpu);
	if (instance.empty()) {
		gpu.VRAMLoad = 0.0;
		return;
	}

	if (PdhOpenQueryW(nullptr, 0, &gpu.query) != ERROR_SUCCESS) {
		gpu.VRAMLoad = 0.0;
		return;
	}

	wchar_t counterPath[512];
	swprintf_s(counterPath, L"\\GPU Adapter Memory(%s)\\Dedicated Usage", instance.c_str());

	if (PdhAddCounterW(gpu.query, counterPath, 0, &gpu.counter) != ERROR_SUCCESS) {
		PdhCloseQuery(gpu.query);
		gpu.VRAMLoad = 0.0;
		return;
	}

	PdhCollectQueryData(gpu.query);

	PDH_FMT_COUNTERVALUE value;

	if (PdhGetFormattedCounterValue(gpu.counter, PDH_FMT_LARGE, nullptr, &value) == ERROR_SUCCESS) {
		gpu.UsedVRAM = ToMB(static_cast<double>(value.largeValue));
	}

	gpu.VRAMLoad = min((gpu.UsedVRAM / gpu.VRAM) * 100.0, 100.0);

	PdhCloseQuery(gpu.query);
}

void GPU_M::RunGPUFirstMeasurements(GPU& gpu)
{
	if (PdhOpenQueryW(nullptr, 0, &gpu.query) != ERROR_SUCCESS) {
		gpu.Load = -1.0;
		return;
	}

	const wchar_t* counterPath = L"\\GPU Engine(*)\\Utilization Percentage";
	if (PdhAddEnglishCounterW(gpu.query, counterPath, 0, &gpu.counter) != ERROR_SUCCESS) {
		gpu.Load = -1.0;
		PdhCloseQuery(gpu.query);
		return;
	}

	PdhCollectQueryData(gpu.query);
}

void GPU_M::RunGPUSecondMeasurements(GPU& gpu)
{
	if (PdhCollectQueryData(gpu.query) != ERROR_SUCCESS) {
		PdhCloseQuery(gpu.query);
		gpu.Load = -1.0;
		return;
	}
}

void GPU_M::GetGPULoad(GPU& gpu)
{
	DWORD bufferSize = 0;
	DWORD itemCount = 0;
	PDH_STATUS status = PdhGetFormattedCounterArrayW(
		gpu.counter,
		PDH_FMT_DOUBLE,
		&bufferSize,
		&itemCount,
		nullptr);

	if (status != PDH_MORE_DATA || bufferSize == 0) {
		PdhCloseQuery(gpu.query);
		gpu.Load = 0.0;
		return;
	}

	vector<BYTE> buffer(bufferSize);
	auto* items = reinterpret_cast<PDH_FMT_COUNTERVALUE_ITEM_W*>(buffer.data());

	if (PdhGetFormattedCounterArrayW( gpu.counter, PDH_FMT_DOUBLE, &bufferSize, &itemCount, items) != ERROR_SUCCESS
		) {
		PdhCloseQuery(gpu.query);
		gpu.Load = 0.0;
		return;
	}

	wstring targetLuid = FormatLUIDForPDH(gpu.LUID);

	map<wstring, double> engineTotals;

	for (DWORD i = 0; i < itemCount; i++) {
		if (items[i].FmtValue.CStatus != ERROR_SUCCESS) continue;

		wstring iName = items[i].szName;

		size_t luidPos = iName.find(targetLuid);
		if (luidPos != wstring::npos) {
			wstring engineKey = iName.substr(luidPos + targetLuid.length());
			engineTotals[engineKey] += items[i].FmtValue.doubleValue;
		}
	}

	PdhCloseQuery(gpu.query);

	double maxUsage = 0.0;
	for (const auto& [engine, usage] : engineTotals) {
		maxUsage = max(maxUsage, usage);
	}

	gpu.Load = min(maxUsage, 100.0);
}
