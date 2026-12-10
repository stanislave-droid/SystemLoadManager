#pragma once
#include <windows.h>
#include <iostream>
#include "Memory_M.h"
#include "CPU_M.h"
#include "Disk_M.h"
#include "tabulate.hpp"

using namespace tabulate;
using namespace std;

class MeasurementsSwitcher
{
public:
	virtual void preload() = 0;

	virtual void staticMeasurements() = 0;
	virtual void preMeasurements() = 0;
	virtual void finalMeasurements()  = 0;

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

