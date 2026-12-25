/* SPDX-License-Identifier: GPL-3.0-or-later */
#include "types.h"
#include "memcard.h"

/* the card library's calls, by the number MapMemoryCardErrorCode reads a result with */
enum {
    MEMORY_CARD_CALL_CLOSE = 3
};

s32 FinishMemoryCardCall(void *, s32, s32, s32 *);
s32 sceMcClose(s32);

s32 CloseMemoryCardFile(SAVE *save, s32 fd) {
    return FinishMemoryCardCall(&save->mc, sceMcClose(fd), MEMORY_CARD_CALL_CLOSE, 0);
}
