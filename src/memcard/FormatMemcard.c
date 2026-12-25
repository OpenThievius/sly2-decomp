/* SPDX-License-Identifier: GPL-3.0-or-later */
#include "types.h"
#include "memcard.h"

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

/* the card menu (MEMCARDMENU of memcardmenu.h, C++ only) as far as this file reads it */
typedef struct MENU {
    /* 0x00 */ u8 unknown_0x0[0x44];
    /* 0x44 */ s32 phase;
} MENU;

s32 FinishMemoryCardCall(void *, s32, s32, s32 *);
void SetMemoryCardDisplayMode(MENU *, s32);
s32 sceMcFormat(s32, s32);
extern MENU B_002E6550;

s32 FormatMemcard(SAVE *save) {
    s32 error;

    error = FinishMemoryCardCall(&save->mc, sceMcFormat(save->port, save->slot), MEMORY_CARD_CALL_FORMAT, 0);
    if (error != 0) {
        save->cardState = MEMORY_CARD_STATE_UNFORMATTED;
        SetMemoryCardDisplayMode(&B_002E6550, CARD_MENU_PHASE_FAILED);
    } else {
        save->cardState = MEMORY_CARD_STATE_FORMATTED;
    }
    return error;
}
