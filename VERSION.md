# unreleased

## release date

### added

- New class `Navigation` for navigation menu
- Console out of navigation menus table
- Detection of `VK_RIGHT` and `VK_LEFT` to switch navigation menu

### fixed

- Changed `wstringToString` in `Disk_M` class to a new standart of C++ 17 - now use `WideCharToMultiByte`

# v1.1

## 25.11.2026 + 30.11.2026

### fixed

- Formula for CPU load calculations

# v1.0

## 04.11.2026

Created App.

README.md:

That`s an application written in C++ to get information on system status.

It delivers its owner some useful information about CPU, memory and disks.

You can get: CPU and memory load + free memory - these values update every 300 ms; CPU cores, threads and base speed; total memory in MB. For disks: the program scans your computer for available drives and gets their name, free, used and total space.

All that information is written in the console in a table view, and some of this info shows certain colors depending on its state.

For smooth re-rendering of values, a console handler was used.
