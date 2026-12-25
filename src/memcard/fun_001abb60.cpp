// SPDX-License-Identifier: GPL-3.0-or-later
#include "types.h"
#include "memcard.h"

struct MEMCARDMENU;

extern "C" s32 PollMemoryCard(); /* retail leaves its argument in $a0 */
extern "C" s32 CreateSaveDirectory(SAVE *);
extern "C" s32 WriteSaveSlot(SAVE *, SLOT *);
extern "C" void SetMemoryCardDisplayMode(MEMCARDMENU *, s32);
extern MEMCARDMENU B_002E6550;

/* the card menu's phase (SetMemoryCardDisplayMode) */
enum {
    CARD_MENU_PHASE_FAILED = 3
};

/* The save job: writes the save directory again and the current slot in it. */
extern "C" s32 func_001ABB60(SAVE *save) {
    s32 error = PollMemoryCard();
    if (error == 0) {
        error = CreateSaveDirectory(save);
        if (error == 0) {
            error = WriteSaveSlot(save, save->pslotCur);
        }
    }
    if (error != 0) {
        SetMemoryCardDisplayMode(&B_002E6550, CARD_MENU_PHASE_FAILED);
    }
    return error;
}
