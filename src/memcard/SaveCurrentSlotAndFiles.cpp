// SPDX-License-Identifier: GPL-3.0-or-later
#include "types.h"
#include "memcard.h"

struct MEMCARDMENU;

extern "C" s32 PollMemoryCard(SAVE *);
extern "C" s32 CreateSaveDirectory(SAVE *);
extern "C" s32 WriteSaveSlot(SAVE *, SAVESLOT *);
extern "C" void SetMemoryCardDisplayMode(MEMCARDMENU *, s32);
extern MEMCARDMENU g_memcardmenu;

/* the card menu's phase (SetMemoryCardDisplayMode) */
enum {
    CARD_MENU_PHASE_FAILED = 3
};

/* The save job: writes the save directory again and the current slot in it. */
extern "C" s32 SaveCurrentSlotAndFiles(SAVE *save) {
    s32 error = PollMemoryCard(save);
    if (error == 0) {
        error = CreateSaveDirectory(save);
        if (error == 0) {
            error = WriteSaveSlot(save, save->pslotCur);
        }
    }
    if (error != 0) {
        SetMemoryCardDisplayMode(&g_memcardmenu, CARD_MENU_PHASE_FAILED);
    }
    return error;
}
