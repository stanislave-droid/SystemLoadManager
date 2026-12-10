#pragma once
#include <string>
#include <vector>
#include "tabulate.hpp"
#include <iostream>;

class Navigation
{
private:
	const std::vector<std::string> MENUS = { "BASE" ,"CPU", "MEMORY", "DISK" };
	tabulate::Table NavigationTable;

public:
	enum class MENU {
		BASE,
		CPU,
		MEMORY,
		DISK
	};
	enum class Key {
		RIGHT,
		LEFT
	};

	int currentMenu = (int)MENU::BASE;
	bool isChanging = false;

	Navigation();
	void updateNavigation();
	void changeStateOnKey(Key key);
	tabulate::Table render();
};

