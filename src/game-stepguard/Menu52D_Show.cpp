#include "menu.h"
#include "blot.h"
extern "C" {
void Menu52D_Show(MENU *menu) {
    if (menu->pblot) {
        menu->Slot10();
        menu->pblot->Select(-1);
    }
}
}
