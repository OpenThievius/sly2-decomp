// SPDX-License-Identifier: GPL-3.0-or-later
#include "blot.h"
#include "memcardmenu.h"
extern "C" {
void MemcardMenu_SetState(MEMCARDMENU *menu, int state) {
    menu->state = state;
    if (menu->pblot) {
        menu->Slot10();
        menu->pblot->Select(-1);
    }
}
}
