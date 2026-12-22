#include <iostream>
#include <Windows.h>
#include "MeasurementsSwitcher.h"
#include <thread>
#include "tabulate.hpp"
#include "Navigation.h"
#include <array>

using namespace std;
using namespace tabulate;

void SetCursorPosition(int x, int y) {
	HANDLE hConsole = GetStdHandle(STD_OUTPUT_HANDLE);
	COORD pos = { static_cast<SHORT>(x), static_cast<SHORT>(y) };
	SetConsoleCursorPosition(hConsole, pos);
}

void ShowConsoleCursor(bool state) {
	HANDLE hConsole = GetStdHandle(STD_OUTPUT_HANDLE);
	CONSOLE_CURSOR_INFO cursorInfo;
	GetConsoleCursorInfo(hConsole, &cursorInfo);
	cursorInfo.bVisible = state;
	SetConsoleCursorInfo(hConsole, &cursorInfo);
}

void ClearConsole() {
	CONSOLE_SCREEN_BUFFER_INFO csbi;
	HANDLE hConsole = GetStdHandle(STD_OUTPUT_HANDLE);
	DWORD written;
	DWORD cellCount;
	COORD pos = { static_cast<SHORT>(0), static_cast<SHORT>(4) };
	
	if (hConsole == INVALID_HANDLE_VALUE) return;

	if (!GetConsoleScreenBufferInfo(hConsole, &csbi)) return;
	cellCount = csbi.dwSize.X * csbi.dwSize.Y;

	auto Color = FOREGROUND_RED | FOREGROUND_BLUE | FOREGROUND_GREEN;

	FillConsoleOutputCharacter(hConsole, 0, cellCount, pos, &written);
	FillConsoleOutputAttribute(hConsole, Color, cellCount, pos, &written);

	SetConsoleCursorPosition(hConsole, pos);
	SetConsoleTextAttribute(hConsole, Color);
}

int main() {

	std::cout << "Hello world" << std::endl;
	cout << "My name is Drochak Stanislav." << endl;
	cout << "It`s my coursework for Software Engineering." << endl;
	cout << "It`s a System Resource Monitor; it shows some properties of your system and some of them in real time," << endl;
	cout << "such as CPU and memory load with a nice and colorful interface." << endl;
	cout << "It`s a console application, but it has a great interface with colorful cells for more information." << endl;
	cout << "To continue, press any key: ";
	cin.get();
	system("cls");

#pragma region preload

	BASE BASE_M;
	CPU CPU_M;
	GPU GPU_M;

	array<MeasurementsSwitcher*, 4> MSArray = { &BASE_M, &CPU_M, &GPU_M, &CPU_M };

	for (const auto ms : MSArray) {
		ms->preload();
	}

	Navigation nav;

#pragma endregion

	ShowConsoleCursor(false);

	while (true) {
		if (GetAsyncKeyState(VK_RIGHT) && 0x8000) {
			nav.changeStateOnKey(Navigation::Key::RIGHT);
		}
		if (GetAsyncKeyState(VK_LEFT) && 0x8000) {
			nav.changeStateOnKey(Navigation::Key::LEFT);
		}

		if (nav.currentMenu > MSArray.size() - 1 || nav.currentMenu < 0) {
			cerr << "Invalid currentMenu value." << endl;
			nav.currentMenu = Navigation::MENU::BASE;
			nav.updateNavigation();
			Sleep(1000);
		}

		/* Static measurements */
		MSArray.at(nav.currentMenu)->staticMeasurements();

		/* Pre-measurements */
		MSArray.at(nav.currentMenu)->preMeasurements();

		Sleep(300);

		/* Final measurements */
		MSArray.at(nav.currentMenu)->finalMeasurements();

		/* Console out */
		if (nav.isChanging) {
			ClearConsole();
		}

		SetCursorPosition(0, 0);

		cout << "SYSTEM RESOURCE MONITOR" << endl;
		cout << nav.render() << endl;

		switch (nav.currentMenu) {
		case Navigation::MENU::BASE: 
			BASE_M.render();
			break;
		case Navigation::MENU::CPU:
			CPU_M.render();
			break;
		case Navigation::MENU::GPU:
			GPU_M.render();
			break;
		default: 
			cout << "This page doesn`t exist." << endl;
			break;
		}

		nav.isChanging = false;
	}

	ShowConsoleCursor(true);
	return 0;
}