#include "MeasurementsSwitcher.h"

tabulate::Color MeasurementsSwitcher::GetColorOnLoad( double value) {
	if (value > 70) return Color::red;
	else if (value < 70 && value > 30) return Color::yellow;
	else return Color::green;
}

#pragma region BASE

void BASE::preload()
{
#pragma region CPU monitor
	auto cpuLoad = cpu_m.cpuLoad;

	CPUTable.add_row({ "CPU load", "CPU Cores", "Available Threads", "CPU Base Speed" });
	CPUTable.add_row({
		DoubleToString(cpuLoad->cpu_load) + "%",
		std::to_string(cpuLoad->cpu_cores),
		std::to_string(cpuLoad->availableThreads),
		DoubleToString(cpuLoad->cpu_base_speed) + "Ghz"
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
	// Memory
	memory_m.RunMemoryMeasurements();
	auto memoryLoad = memory_m.memoryLoad;
	auto memoryMeasurements = memoryLoad->memory_measurement;
	MemoryTable[1][0].set_text(std::to_string(memoryLoad->memory_load) + "%");
	MemoryTable[1][1].set_text(std::to_string(memoryLoad->memory_free) + memoryMeasurements);
	MemoryTable[1][2].set_text(std::to_string(memoryLoad->memory_total) + memoryMeasurements);

	MemoryTable[1][0].format().font_background_color(GetColorOnLoad(memoryLoad->memory_load));

	// Disk
	disk_m.UpdateMeasurements();
	auto disksInfo = disk_m.disksInfo;

	for (int i = 0; i < disksInfo.size() - 1; i++) {
		int row = i + 1;
		DiskTable[row][0].set_text(disksInfo[i]->disk_name);
		DiskTable[row][1].set_text(std::to_string(disksInfo[i]->total_free) + " " + disksInfo[i]->disk_measurement);
		DiskTable[row][2].set_text(std::to_string(disksInfo[i]->total_used) + " " + disksInfo[i]->disk_measurement);
		DiskTable[row][3].set_text(std::to_string(disksInfo[i]->total_size) + " " + disksInfo[i]->disk_measurement);
	}
}

void BASE::preMeasurements()
{
	cpu_m.RunFirstMeasurements();
}

void BASE::finalMeasurements()
{
	auto cpuLoad = cpu_m.cpuLoad;

	cpu_m.RunSecondMeasurements();
	CPUTable[1][0].set_text(DoubleToString(cpuLoad->cpu_load) + "%");

	CPUTable[1][0].format().font_background_color(GetColorOnLoad(cpuLoad->cpu_load));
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

#pragma region GPU

tabulate::Color GPU::GetGPUNameColor(GPU_M::GPUType type)
{
	switch (type) {
	case GPU_M::NVIDIA:
		return tabulate::Color::green;
	case GPU_M::AMD:
		return tabulate::Color::red;
	case GPU_M::INTEL:
		return tabulate::Color::blue;
	default:
		return tabulate::Color::black;
	}
}

void GPU::preload()
{

}

void GPU::staticMeasurements()
{
	gpu_m.GetGPUsInfo();
	for (auto& gpu : gpu_m.GPUs) {
		gpu_m.GetGPUVRAMLoad(gpu);
	}

	GPU_Tables.clear();
	
	for (const auto& gpu : gpu_m.GPUs) {
		Table gpu_table;

		gpu_table.add_row({ gpu.Name });
		gpu_table.format().font_align(tabulate::FontAlign::center);
		gpu_table[0].format().font_background_color(GetGPUNameColor(gpu.Vendor))
			.padding_right(1).padding_left(1).font_style({tabulate::FontStyle::bold});

		Table gpu_info;

		gpu_info.add_row({ "Load", "VRAM Load", "VRAM Usage", "Shared Ram" });

		gpu_info.add_row({
			DoubleToString(gpu.Load) + "%",
			DoubleToString(gpu.VRAMLoad) + "%",
			DoubleToString(gpu.UsedVRAM) + "/" + DoubleToString(gpu.VRAM) + "MB",
			DoubleToString(gpu.SharedRam) + "MB"
			});

		gpu_info.format().padding(1);
		gpu_info[1][0].format().font_background_color(GetColorOnLoad(gpu.Load));
		gpu_info[1][1].format().font_background_color(GetColorOnLoad(gpu.VRAMLoad));

		for (int row = 0; row < gpu_info.size(); row++) {
			for (int cell = 0; cell < gpu_info.row(1).size(); cell++) {
				gpu_info[row][cell].format().font_align(tabulate::FontAlign::center);
			}
		}

		GPU_Tables.push_back({ gpu_table, gpu_info });
	}

}

void GPU::preMeasurements()
{
	for (auto& gpu : gpu_m.GPUs) {
		gpu_m.RunGPUFirstMeasurements(gpu);
	}
}

void GPU::finalMeasurements()
{
	for (auto& gpu : gpu_m.GPUs) {
		gpu_m.RunGPUSecondMeasurements(gpu);
		gpu_m.GetGPULoad(gpu);
	}
	for (int i = 0; i < GPU_Tables.size(); i++) {
		GPU_Tables[i].Info[1][0].set_text(DoubleToString(gpu_m.GPUs[i].Load) + "%");
		GPU_Tables[i].Info[1][1].set_text(DoubleToString(gpu_m.GPUs[i].VRAMLoad) + "%");
		GPU_Tables[i].Info[1][2].set_text(DoubleToString(gpu_m.GPUs[i].UsedVRAM) + "/" + DoubleToString(gpu_m.GPUs[i].VRAM) + "MB");

		GPU_Tables[i].Info[1][0].format().font_background_color(GetColorOnLoad(gpu_m.GPUs[i].Load));
		GPU_Tables[i].Info[1][1].format().font_background_color(GetColorOnLoad(gpu_m.GPUs[i].VRAMLoad));

		GPU_Tables[i].Main.add_row({ GPU_Tables[i].Info });
	}
}

void GPU::render()
{
	for (auto gpuTable : GPU_Tables) {
		cout << gpuTable.Main << endl;
	}
}

#pragma endregion