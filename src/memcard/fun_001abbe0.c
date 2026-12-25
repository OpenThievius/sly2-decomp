/* SPDX-License-Identifier: GPL-3.0-or-later */
#include "types.h"
#include "memcard.h"

/* the card menu's phase (SetMemoryCardDisplayMode) */
enum {
    CARD_MENU_PHASE_FAILED = 3
};

/* the card menu's state: the prompt it shows, by the id of its text */
enum {
    CARD_PROMPT_AUTOSAVE_FAILED = 35
};

/* the card menu (MEMCARDMENU of memcardmenu.h, C++ only) as far as this file reads it */
typedef struct MENU {
    /* 0x00 */ u8 unknown_0x0[0x44];
    /* 0x44 */ s32 phase;
} MENU;

void BusyMenu_Hide(void *);
s32 PollMemoryCard(SAVE *);
void MemcardMenu_SetState(MENU *, s32);
s32 WriteSaveSlot(SAVE *, SLOT *);
void SetMemoryCardDisplayMode(MENU *, s32);
extern MENU B_002E6550;
extern u8 B_002E65A0[]; /* the busy menu */

/* The autosave job: writes the current slot. */
s32 func_001ABBE0(SAVE *save) {
    s32 error;

    error = PollMemoryCard(save);
    if ((error != 0) || (error = WriteSaveSlot(save, save->pslotCur), (error != 0))) {
        SetMemoryCardDisplayMode(&B_002E6550, CARD_MENU_PHASE_FAILED);
        MemcardMenu_SetState(&B_002E6550, CARD_PROMPT_AUTOSAVE_FAILED);
        BusyMenu_Hide(B_002E65A0);
    }
    return error;
}
