#pragma once
#include <Windows.h>
#include <string>

namespace Utils {
	void wstringToString(const std::wstring& wstr, std::string& str);
	std::string WcharToString(WCHAR* wchar);
	double ToMB(double value);
}