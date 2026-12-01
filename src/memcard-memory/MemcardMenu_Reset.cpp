#include "menu.h"
extern "C" void Menu_Reset(MENU *);

extern "C" void MemcardMenu_Reset(MENU *menu) {
    Menu_Reset(menu);
}
