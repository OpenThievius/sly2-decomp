// SPDX-License-Identifier: GPL-3.0-or-later
#include "menu.h"
#include "blot.h"
/* MEMCARDMENU (memcardmenu.h) as a MENU: its state word follows the base class' 0x40 bytes (MemcardMenu_SetState, MemcardMenu_ClearState) */
struct MEMCARDMENUSTATE : MENU {
    /* 0x40 */ s32 state;
};
extern "C" {
void MemcardMenu_SetState(MEMCARDMENUSTATE *menu, int state) {
    menu->state = state;
    if (menu->pblot) {
        menu->Slot10();
        menu->pblot->Select(-1);
    }
}
}
