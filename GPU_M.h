#pragma once
#include <windows.h>
#include <dxgi1_6.h>
#include <wrl/client.h>
#include <vector>
#include <cstring>
#include "utils.h"
#include <iostream>
#include <map>
#include <pdh.h>
#include <pdhmsg.h>
#include <cstdio>

#pragma comment(lib, "dxgi.lib")
#pragma comment(lib, "pdh.lib")

using Microsoft::WRL::ComPtr;
using namespace std;
using namespace Utils;


class GPU_M
{
public: // Structures and constant variables
	enum GPUType {
		NVIDIA = 0x10DE,
		AMD = 0x1002,
		INTEL = 0x8086
	};

	map<GPUType, string> VENDORS{ { NVIDIA, "NVIDIA"}, {AMD, "AMD"}, { INTEL, "INTEL"} };

	struct GPU {
		string Name = "Graphics Card";
		GPUType Vendor = NVIDIA;
		LUID LUID{ 0,0 };
		double VRAM = 0.0;
		double UsedVRAM = 0.0;
		double VRAMLoad = 0.0;
		double SharedRam = 0.0;
		double Load = 0.0;
		PDH_HQUERY query = nullptr;
		PDH_HCOUNTER counter = nullptr;
	};

private:
	void SetNewGPUDesc(DXGI_ADAPTER_DESC1 &desc);
	IDXGIFactory4* GetFactory();
	void LoadGPUS();
	wstring FormatLUIDForPDH(LUID luid);
	wstring FindGPUMemoryInstance(GPU& gpu);
public:
	vector<GPU> GPUs;

	ComPtr<IDXGIFactory4> Factory4;

	void GetGPUsInfo();
	void GetGPUVRAMLoad(GPU& gpu);
	void RunGPUFirstMeasurements(GPU& gpu);
	void RunGPUSecondMeasurements(GPU& gpu);
	void GetGPULoad(GPU& gpu);

};

