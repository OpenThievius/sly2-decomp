/* SPDX-License-Identifier: GPL-3.0-or-later */
#include "types.h"
#include "memcard.h"
#include "memcardmenu.h"

/* the card library's calls, by the number MapMemoryCardErrorCode reads a result with */
enum {
    MEMORY_CARD_CALL_FORMAT = 16
};

/* SAVE's state and cardState: what the last look at the card found */
enum {
    MEMORY_CARD_STATE_UNFORMATTED = 2,
    MEMORY_CARD_STATE_FORMATTED = 3
};

/* the card menu's phase (SetMemoryCardDisplayMode) */
enum {
    CARD_MENU_PHASE_FAILED = 3
};

s32 FinishMemoryCardCall(void *, s32, s32, s32 *);
void SetMemoryCardDisplayMode(MEMCARDMENU *menu, s32 phase);
s32 sceMcFormat(s32, s32);
extern struct MEMCARDMENU g_memcardmenu;

s32 FormatMemcard(SAVE *save) {
    s32 error;

    error = FinishMemoryCardCall(&save->mc, sceMcFormat(save->port, save->slot), MEMORY_CARD_CALL_FORMAT, 0);
    if (error != 0) {
        save->cardState = MEMORY_CARD_STATE_UNFORMATTED;
        SetMemoryCardDisplayMode(&g_memcardmenu, CARD_MENU_PHASE_FAILED);
    } else {
        save->cardState = MEMORY_CARD_STATE_FORMATTED;
    }
    return error;
}
