#pragma once
#include <Windows.h>
#include <string>
#include <sstream>
#include <iomanip>

namespace Utils {
	void wstringToString(const std::wstring& wstr, std::string& str);
	std::string WcharToString(WCHAR* wchar);
	double ToMB(double value);
	std::string DoubleToString(double value, int precision = 1);
}