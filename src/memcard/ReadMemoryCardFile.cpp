// SPDX-License-Identifier: GPL-3.0-or-later
#include "types.h"
#include "memcard.h"

/* the card library's calls, by the number MapMemoryCardErrorCode reads a result with */
enum {
    MEMORY_CARD_CALL_READ = 5
};

extern "C" {

s32 sceMcRead(s32, void *, s32);
s32 FinishMemoryCardCall(void *, s32, s32, s32 *);

s32 ReadMemoryCardFile(SAVE *save, s32 fd, void *buffer, s32 byteCount, s32 *bytesRead) {
    return FinishMemoryCardCall(&save->mc, sceMcRead(fd, buffer, byteCount), MEMORY_CARD_CALL_READ, bytesRead);
}

}
