/* SPDX-License-Identifier: GPL-3.0-or-later */
#include "types.h"
#include "memcard.h"

/* the card library's calls, by the number MapMemoryCardErrorCode reads a result with */
enum {
    MEMORY_CARD_CALL_MAKE_DIRECTORY = 11
};

/* the game's card result codes (MapMemoryCardErrorCode) */
enum {
    MEMORY_CARD_OK = 0,
    MEMORY_CARD_ALREADY_EXISTS = 24
};

s32 FinishMemoryCardCall(void *, s32, s32, s32 *);
s32 sceMcMkdir(s32, s32, const char *);

s32 CreateMemoryCardDirectory(SAVE *save, const char *directory) {
    s32 error;

    error = FinishMemoryCardCall(&save->mc, sceMcMkdir(save->port, save->slot, directory), MEMORY_CARD_CALL_MAKE_DIRECTORY, 0);
    return ((error ^ MEMORY_CARD_ALREADY_EXISTS) == 0) ? MEMORY_CARD_OK : error;
}
