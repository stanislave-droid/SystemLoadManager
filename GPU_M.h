#pragma once
#include <windows.h>
#include <dxgi1_6.h>
#include <wrl/client.h>
#include <vector>
#include <cstring>
#include "utils.h"
#include <iostream>
#include <map>

#pragma comment(lib, "dxgi.lib")

using Microsoft::WRL::ComPtr;
using namespace std;
using namespace Utils;

class GPU_M
{

public:
	enum GPUType {
		NVIDIA = 0x10DE,
		AMD = 0x1002,
		INTEL = 0x8086
	};

	map<GPUType, string> VENDORS{ { NVIDIA, "NVIDIA"}, {AMD, "AMD"}, { INTEL, "INTEL"} };

	struct GPU {
		string Name = "Graphics Card";
		GPUType Vendor = NVIDIA;
		LUID LUID{0,0};
		double VRAM = 0.0;
		double SharedRam = 0.0;
	};

	vector<GPU> GPUs;

	void GetGPUsInfo();

};

