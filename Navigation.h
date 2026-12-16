#pragma once
#include <string>
#include <vector>
#include "tabulate.hpp"
#include <iostream>;

class Navigation
{
private:
	const std::vector<std::string> MENUS = { "BASE" ,"CPU", "GPU", "MEMORY", "DISK" };
	tabulate::Table NavigationTable;

public:
	enum MENU {
		BASE,
		CPU,
		GPU,
		MEMORY,
		DISK
	};
	enum class Key {
		RIGHT,
		LEFT
	};

	int currentMenu = MENU::BASE;
	bool isChanging = false;

	Navigation();
	void updateNavigation();
	void changeStateOnKey(Key key);
	tabulate::Table render();
};

