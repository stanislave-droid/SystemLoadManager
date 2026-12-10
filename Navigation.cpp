#include "Navigation.h"

void Navigation::updateNavigation()
{
	for (int i = 0; i < MENUS.size(); i++) {
		NavigationTable[0][i].format().font_background_color(tabulate::Color::black);
	}
	NavigationTable[0][currentMenu].format().font_background_color(tabulate::Color::blue);
}

Navigation::Navigation()
{
	NavigationTable.add_row(tabulate::Table::Row_t(MENUS.begin(), MENUS.end()));

	NavigationTable.format().font_align(tabulate::FontAlign::center);
	NavigationTable[0][(int)currentMenu].format().font_background_color(tabulate::Color::blue);
}

void Navigation::changeStateOnKey(Key key)
{
	int prevCurrentMenu = currentMenu;
	if (key == Key::RIGHT && currentMenu < MENUS.size() - 1)  currentMenu++;
	if (key == Key::LEFT && currentMenu > 0) currentMenu--;

	if (prevCurrentMenu != currentMenu) {
		updateNavigation();
		isChanging = true;
	}
}

tabulate::Table Navigation::render()
{
	return NavigationTable;
}
