#pragma once
#include <windows.h>
#include <iostream>
#include "Memory_M.h"
#include "CPU_M.h"
#include "Disk_M.h"
#include "GPU_M.h"
#include "tabulate.hpp"

using namespace tabulate;
using namespace std;

class MeasurementsSwitcher
{
protected:
	tabulate::Color GetColorOnLoad(double value);
public:
	/* Happens once at the start to preload all resources */
	virtual void preload() = 0; 

	/* Every time at the beginning of the loop  */
	virtual void staticMeasurements() = 0; 
	/* Every time after static, before sleep */
	virtual void preMeasurements() = 0; 
	/* Every time after sleep */
	virtual void finalMeasurements()  = 0; 

	/* Renders all acquired data */
	virtual void render() = 0; 

	virtual ~MeasurementsSwitcher() = default;
};

class BASE : public MeasurementsSwitcher {
public:
	CPU_M cpu_m;
	Memory_M memory_m;
	Disk_M disk_m;

	tabulate::Table CPUTable;
	tabulate::Table MemoryTable;
	tabulate::Table DiskTable;

	void preload() override;

	void staticMeasurements() override;
	void preMeasurements() override;
	void finalMeasurements() override;

	void render() override;
};

class CPU : public MeasurementsSwitcher {
public:
	void preload() override;

	void staticMeasurements() override;
	void preMeasurements() override;
	void finalMeasurements() override;

	void render() override;
};

class GPU : public MeasurementsSwitcher {
	struct GPU_Table {
		Table Main;
		Table Info;
	};

	GPU_M gpu_m;
	vector <GPU_Table> GPU_Tables;
	tabulate::Color GetGPUNameColor(GPU_M::GPUType type);
public:
	void preload() override;

	void staticMeasurements() override;
	void preMeasurements() override;
	void finalMeasurements() override;

	void render() override;
};
