// SPDX-License-Identifier: GPL-3.0-or-later
#include "types.h"
#include "memcard.h"
#include "memcardmenu.h"

/* the card menu's phase (SetMemoryCardDisplayMode) */
enum {
    CARD_MENU_PHASE_FAILED = 3
};

s32 PollMemoryCard(SAVE *);
s32 CreateSaveDirectory(SAVE *);
s32 InitAndWriteSaveSlot(SAVE *, SLOT *);
void SetMemoryCardDisplayMode(MENU *, s32);
extern MEMCARDMENU B_002E6550;

/* The erase job: writes a fresh save over the slot picked on the menu. */
s32 func_001ABC68(SAVE *save)
{
    s32 error = PollMemoryCard(save);
    if (error == 0) {
        error = CreateSaveDirectory(save);
        if (error == 0) {
            error = InitAndWriteSaveSlot(save, save->pslotInit);
        }
    }
    if (error != 0) {
        SetMemoryCardDisplayMode(&B_002E6550, CARD_MENU_PHASE_FAILED);
    }
    return error;
}
