/* SPDX-License-Identifier: GPL-3.0-or-later */
#include "types.h"
#include "memcard.h"

/* the card library's calls, by the number MapMemoryCardErrorCode reads a result with */
enum {
    MEMORY_CARD_CALL_OPEN = 2
};

s32 FinishMemoryCardCall(void *, s32, s32, s32 *);
s32 sceMcOpen(s32, s32, const char *, s32);

s32 OpenMemoryCardFile(SAVE *save, const char *path, s32 mode, s32 *fd) {
    return FinishMemoryCardCall(&save->mc, sceMcOpen(save->port, save->slot, path, mode), MEMORY_CARD_CALL_OPEN, fd);
}
