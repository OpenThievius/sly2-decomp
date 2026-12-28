// SPDX-License-Identifier: GPL-3.0-or-later
#include "memcardmenu.h"
#include "blot.h"
#ifdef VERSION_EU
#include "titlemenu.h"
extern "C" TITLEMENU g_titlemenu;
#endif

/* the card menu's state: the prompt it shows, by the id of its text */
enum {
    CARD_PROMPT_NONE = -1
};

extern "C" {
void MemcardMenu_ClearState(MEMCARDMENU *menu) {
    menu->state = CARD_PROMPT_NONE;
    if (menu->pblot) {
        menu->Slot11();
        menu->pblot->Hide();
    }
#ifdef VERSION_EU
    g_titlemenu.fNewGamePending = 0;
#endif
}
}
