#include "utils.h"

namespace Utils {

	void wstringToString(const std::wstring& wstr, std::string& str)
	{
		if (wstr.empty()) {
			str.clear();
			return;
		}

		int size = WideCharToMultiByte(CP_UTF8, 0, wstr.data(), static_cast<int>(wstr.size()), nullptr, 0, nullptr, nullptr);

		if (size <= 0) {
			str = "";
		}

		std::string s(size, '\0');

		WideCharToMultiByte(CP_UTF8, 0, wstr.data(), static_cast<int>(wstr.size()), s.data(), size, nullptr, nullptr);

		str = s;
	}

	std::string WcharToString(WCHAR* wchar_str)
	{
		if (!wchar_str) return "";

		int size = WideCharToMultiByte(CP_UTF8, 0, wchar_str, -1, NULL, 0, NULL, NULL);
		if (size <= 0) return "";

		std::string str(size - 1, 0);

		WideCharToMultiByte(CP_UTF8, 0, wchar_str, -1, &str[0], size, NULL, NULL);

		return str;
	}

	double ToMB(double value)
	{
		return value / 1024.0 / 1024.0;
	}

	std::string DoubleToString(double value, int precision)
	{
		std::ostringstream stream;

		stream << std::fixed << std::setprecision(precision) << value;

		return stream.str();
	}
}