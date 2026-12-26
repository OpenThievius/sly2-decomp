// SPDX-License-Identifier: GPL-3.0-or-later
#include "menu.h"
#include "blot.h"
#ifdef VERSION_EU
#include "titlemenu.h"
extern "C" TITLEMENU B_003DA530;
#endif

/* the card menu's state: the prompt it shows, by the id of its text */
enum {
    CARD_PROMPT_NONE = -1
};

/* MEMCARDMENU (memcardmenu.h) as a MENU: its state word follows the base class' 0x40 bytes (MemcardMenu_SetState, MemcardMenu_ClearState) */
struct MEMCARDMENUSTATE : MENU {
    /* 0x40 */ s32 state;
};
extern "C" {
void MemcardMenu_ClearState(MEMCARDMENUSTATE *menu) {
    menu->state = CARD_PROMPT_NONE;
    if (menu->pblot) {
        menu->Slot11();
        menu->pblot->Hide();
    }
#ifdef VERSION_EU
    B_003DA530.fNewGamePending = 0;
#endif
}
}
