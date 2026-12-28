#include "menu.h"
#include "blot.h"
extern "C" {
void Menu52D_Hide(MENU *menu) {
    if (menu->pblot) {
        menu->Slot11();
        menu->pblot->Hide();
    }
}
}
