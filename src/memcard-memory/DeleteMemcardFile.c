/* SPDX-License-Identifier: GPL-3.0-or-later */
#include "memcard.h"

/* the card library's calls, by the number MapMemoryCardErrorCode reads a result with */
enum {
    MEMORY_CARD_CALL_DELETE = 15
};

/* the game's card result codes (MapMemoryCardErrorCode) */
enum {
    MEMORY_CARD_OK = 0,
    MEMORY_CARD_NOT_FOUND = 14
};

s32 FinishMemoryCardCall(MEMCARD *card, s32 callResult, s32 call, s32 *value);
s32 sceMcDelete(s32 port, s32 slot, const char *name);

/* Deletes a file of the card; one that is not there counts as deleted. */
s32 DeleteMemcardFile(SAVE *save, const char *name) {
    s32 error;

    error = FinishMemoryCardCall(&save->mc, sceMcDelete(save->port, save->slot, name), MEMORY_CARD_CALL_DELETE, 0);
    return ((error ^ MEMORY_CARD_NOT_FOUND) == 0) ? MEMORY_CARD_OK : error;
}
