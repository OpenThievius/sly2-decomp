// SPDX-License-Identifier: GPL-3.0-or-later
#include "types.h"
#include "memcard.h"
#include "memcardmenu.h"

/* the card menu's phase (SetMemoryCardDisplayMode) */
enum {
    CARD_MENU_PHASE_FAILED = 3
};

extern "C" s32 PollMemoryCard(SAVE *);
extern "C" s32 CreateSaveDirectory(SAVE *);
extern "C" s32 InitAndWriteSaveSlot(SAVE *, SAVESLOT *);
extern "C" void SetMemoryCardDisplayMode(MEMCARDMENU *menu, s32 phase);
extern MEMCARDMENU g_memcardmenu;

/* The erase job: writes a fresh save over the slot picked on the menu. */
extern "C" s32 EraseSaveSlot(SAVE *save)
{
    s32 error = PollMemoryCard(save);
    if (error == 0) {
        error = CreateSaveDirectory(save);
        if (error == 0) {
            error = InitAndWriteSaveSlot(save, save->pslotInit);
        }
    }
    if (error != 0) {
        SetMemoryCardDisplayMode(&g_memcardmenu, CARD_MENU_PHASE_FAILED);
    }
    return error;
}
