# unreleased

## release date

### added

# v2.0 - Big Update

## 22.12.2026

### added

- New class `Navigation` for navigation menu with 2 functions: `changeStateOnKey` to change menu on pressed key and `render` to return fully created table.
- Console out of navigation menus table
- Detection of `VK_RIGHT` and `VK_LEFT` to switch navigation menu
- New architecture for multiTab processing, using `switch` and new classes structure with abstract class `MeasurementsSwitcher` to make easier add new tabs or change previous, now to create new tab you can just create new class from abstract and fill up neaded functions + add new enum type and add this new tab to the switches.
- Added new function to the `Navigation` called `updateNavigation` to easier update the values
- New namespace `Utils` for helper functions
- Added `GPU` tab in navigation with basic logic to get GPU info
- Added file `GUIDE.md` to have some useful information about the project and how to work with some features, for example about the steps to add new navigation tabs to the project
- To file `utils` added 2 helper functions: `WcharToString` and `ToMB`.
- Functions to get GPU load: private: `SetNewGPUDesc` - sets almost all fields in GPU struct; `GetFactory` - helper function to get relevant `factory4` from DXGI; `FormatLUIDForPDH` - just creates formated str for PDH query; public: `RunGPUFirstMeasurements` and `RunGPUSecondMeasurements` to get load of GPU; `GetGPULoad` - calculates GPU load from 2 previous measurements
- Added function to get `VRAM usage`: `GetGPUVRAMLoad` - gets information about amount of used VRAM and its percentage, and `FindGPUMemoryInstance` - to get PDH instance name

### updated

- All preload resources transported to that new class `BASE`
- Added `bool isChanging` to the function `changeStateOnKey` and rewrote it to be safier and more efficient. That variable changes from the main file after render is complete
- Updated readme, added `MeasurementsSwitcher` class description
- The way in main file uses `MeasurementsSwitcher` classes, from `switch` to the `std::array` and direct access, except rendering for better flexibility
- Function `wstringToString` transported to the new namespace `Utils`
- Now each cycle update the disks space number
- Switched from `enum class` to basic `enum` in `Navigation.h`
- Updated `README.md`, added description about `GPU` class and `utils` file
- Added description to abstract class's functions in the `MeasurementsSwitcher`
- Transported function `DoubleToString` from `CPU_M` to `utils`
- In `GPU` class from `MeasurementsSwitcher` updated functions to get all necessary data for GPU
- Updated GPU page to show VRAM usage info and deleted console out for LUID
- Updated `GPU` page, now uses `tabulate` to show information in table view
- Changed a little function `GetColorOnLoad` in `MeasurementsSwitcher`, transfered into the class and changed return type to `tabulate::Color`

### fixed

- Changed `wstringToString` in `Disk_M` class to a new standart of C++ 17 - now use `WideCharToMultiByte`

# v1.1

## 25.11.2026 + 30.11.2026

### fixed

- Formula for CPU load calculations

# v1.0

## 04.11.2026

Created App.

### added

- Classes `Disk_M`, `Memory_M`, `CPU_M` and first functions.
- `CPU_M`: main functions: `RunFirstMeasurements`, `RunSecondMeasurements`,
  secondary functions: `FileTimeToInt64`, `GetMeasurements`, `CalculateCPULoad`, `RoundToDecimal`, `GetCPUCoresCount`, `GetCPUBaseSpeed`. As well as structures and variables: struct `CPULoad`, `Measurement`, and vars `firstMeasurement`, `secondMeasurement`, and main variable `cpuLoad`
- `Memory_M`: main functions: `RunMemoryMeasurements`, secondary functions: `GetMemoryLoad`, `GetAvailableMemory`, as well as structure `MemoryLoad`, and variables: `memStatusEx`, `memoryLoad`
- `Disk_M`: Launches measurements from its constructor, secondary functions: `wstringToString`, `BytesToGB`, `GetDiskInfo`, `GetDiskCount`, and structure `DiskInfo` + 2 variables: `disksInfo` and `drives`
- Putted those features together in main file, paired with interface + tables from `tabulate`

README.md:

That`s an application written in C++ to get information on system status.

It delivers its owner some useful information about CPU, memory and disks.

You can get: CPU and memory load + free memory - these values update every 300 ms; CPU cores, threads and base speed; total memory in MB. For disks: the program scans your computer for available drives and gets their name, free, used and total space.

All that information is written in the console in a table view, and some of this info shows certain colors depending on its state.

For smooth re-rendering of values, a console handler was used.
