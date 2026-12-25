// SPDX-License-Identifier: GPL-3.0-or-later
#include "types.h"
#include "memcard.h"

/* the card library's calls, by the number MapMemoryCardErrorCode reads a result with */
enum {
    MEMORY_CARD_CALL_WRITE = 6
};

extern "C" {
int FinishMemoryCardCall(void *, int, int, int *);
int sceMcWrite(int, void *, int);

/* Returns FinishMemoryCardCall's result: retail leaves it in $v0 for the caller (WriteMemoryCardKeyedFile reads it). */
int WriteMemoryCardFile(SAVE *save, int fd, void *buffer, int byteCount, int *bytesWritten) {
    return FinishMemoryCardCall(&save->mc, sceMcWrite(fd, buffer, byteCount), MEMORY_CARD_CALL_WRITE, bytesWritten);
}

}
