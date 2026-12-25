// SPDX-License-Identifier: GPL-3.0-or-later
#include "memcardmenu.h"
#include "blot.h"

/* the card menu's state: the prompt it shows, by the id of its text */
enum {
    CARD_PROMPT_NONE = -1
};

extern "C" {
void MemcardMenu_SetState(MEMCARDMENU *menu, s32 state);
#ifdef __mips__
void Menu_PostLoad();
#else
void Menu_PostLoad(MENU *);
#endif

void MemcardMenu_PostLoad(MEMCARDMENU *menu) {
    s32 state;
    BLOT *blot;

#ifdef __mips__
    Menu_PostLoad(); /* retail leaves its argument in $a0 */
#else
    Menu_PostLoad(menu);
#endif
    blot = menu->pblot;
    if (blot != 0) {
        blot->fSlowsClock = 1;
        state = menu->state;
        if (state != CARD_PROMPT_NONE) {
            MemcardMenu_SetState(menu, state);
        }
    }
}
}
