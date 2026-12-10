#include "MeasurementsSwitcher.h"

void GetColorOnLoad(Color& color, double value) {
	if (value > 70) color = Color::red;
	else if (value < 70 && value > 30) color = Color::yellow;
	else color = Color::green;
}

#pragma region BASE

void BASE::preload()
{
#pragma region CPU monitor
	auto cpuLoad = cpu_m.cpuLoad;

	CPUTable.add_row({ "CPU load", "CPU Cores", "Available Threads", "CPU Base Speed" });
	CPUTable.add_row({
		CPU_M::DoubleToString(cpuLoad->cpu_load) + "%",
		std::to_string(cpuLoad->cpu_cores),
		std::to_string(cpuLoad->availableThreads),
		CPU_M::DoubleToString(cpuLoad->cpu_base_speed) + "Ghz"
		});
#pragma endregion

#pragma region Memory monitor
	auto memoryLoad = memory_m.memoryLoad;

	MemoryTable.add_row({ "Memory load", "Free memory", "Total memory" });
	MemoryTable.add_row({
		std::to_string(memoryLoad->memory_load) + "%",
		std::to_string(memoryLoad->memory_free) + memoryLoad->memory_measurement,
		std::to_string(memoryLoad->memory_total) + memoryLoad->memory_measurement,
		});
#pragma endregion 

#pragma region Disk monitor
	auto disksInfo = disk_m.disksInfo;

	DiskTable.format().multi_byte_characters(true);
	DiskTable.add_row({ "Disk name", "Free space", "Used space", "Total space" });
	DiskTable[0][1].format().font_color(tabulate::Color::green);
	DiskTable[0][2].format().font_color(tabulate::Color::red);
	DiskTable[0][3].format().font_color(tabulate::Color::blue);

	for (const auto& diskInfo : disksInfo) {
		DiskTable.add_row({
			diskInfo->disk_name,
			std::to_string(diskInfo->total_free) + " " + diskInfo->disk_measurement,
			std::to_string(diskInfo->total_used) + " " + diskInfo->disk_measurement,
			std::to_string(diskInfo->total_size) + " " + diskInfo->disk_measurement,
			});

		DiskTable[DiskTable.size() - 1][1].format().font_background_color(tabulate::Color::green);
		DiskTable[DiskTable.size() - 1][2].format().font_background_color(tabulate::Color::red);
		DiskTable[DiskTable.size() - 1][3].format().font_background_color(tabulate::Color::blue);
	}
#pragma endregion
}

void BASE::render()
{
	cout << CPUTable << endl;
	cout << MemoryTable << endl;
	cout << DiskTable << endl;
}

void BASE::staticMeasurements() 
{
	memory_m.RunMemoryMeasurements();
	auto memoryLoad = memory_m.memoryLoad;
	auto memoryMeasurements = memoryLoad->memory_measurement;
	MemoryTable[1][0].set_text(std::to_string(memoryLoad->memory_load) + "%");
	MemoryTable[1][1].set_text(std::to_string(memoryLoad->memory_free) + memoryMeasurements);
	MemoryTable[1][2].set_text(std::to_string(memoryLoad->memory_total) + memoryMeasurements);

	Color memoryLoadColor = Color::green;
	GetColorOnLoad(memoryLoadColor, memoryLoad->memory_load);
	MemoryTable[1][0].format().font_background_color(memoryLoadColor);
}

void BASE::preMeasurements()
{
	cpu_m.RunFirstMeasurements();
}

void BASE::finalMeasurements()
{
	auto cpuLoad = cpu_m.cpuLoad;

	cpu_m.RunSecondMeasurements();
	CPUTable[1][0].set_text(CPU_M::DoubleToString(cpuLoad->cpu_load) + "%");

	Color cpuLoadColor = Color::green;
	GetColorOnLoad(cpuLoadColor, cpuLoad->cpu_load);
	CPUTable[1][0].format().font_background_color(cpuLoadColor);
}

#pragma endregion

#pragma region CPU

void CPU::preload()
{
	return;
}

void CPU::staticMeasurements()
{
}

void CPU::preMeasurements()
{
}

void CPU::finalMeasurements()
{
}

void CPU::render()
{
	cout << "CPU page" << endl;
}

#pragma endregion