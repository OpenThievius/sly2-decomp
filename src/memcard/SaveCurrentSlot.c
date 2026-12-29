/* SPDX-License-Identifier: GPL-3.0-or-later */
#include "types.h"
#include "memcard.h"
#include "memcardmenu.h"
struct MENU;

/* the card menu's phase (SetMemoryCardDisplayMode) */
enum {
    CARD_MENU_PHASE_FAILED = 3
};

/* the card menu's state: the prompt it shows, by the id of its text */
enum {
    CARD_PROMPT_AUTOSAVE_FAILED = 35
};

void BusyMenu_Hide(struct MENU *menu);
s32 PollMemoryCard(SAVE *);
void MemcardMenu_SetState(MEMCARDMENU *menu, int state);
s32 WriteSaveSlot(SAVE *, SAVESLOT *);
void SetMemoryCardDisplayMode(MEMCARDMENU *menu, s32 phase);
extern struct MEMCARDMENU g_memcardmenu;
extern struct MENU g_busymenu; /* the busy menu */

/* The autosave job: writes the current slot. */
s32 SaveCurrentSlot(SAVE *save) {
    s32 error;

    error = PollMemoryCard(save);
    if ((error != 0) || (error = WriteSaveSlot(save, save->pslotCur), (error != 0))) {
        SetMemoryCardDisplayMode(&g_memcardmenu, CARD_MENU_PHASE_FAILED);
        MemcardMenu_SetState(&g_memcardmenu, CARD_PROMPT_AUTOSAVE_FAILED);
        BusyMenu_Hide(&g_busymenu);
    }
    return error;
}
