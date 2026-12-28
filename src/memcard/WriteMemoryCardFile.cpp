// SPDX-License-Identifier: GPL-3.0-or-later
#include "memcard.h"

/* the card library's calls, by the number MapMemoryCardErrorCode reads a result with */
enum {
    MEMORY_CARD_CALL_WRITE = 6
};

extern "C" {
int FinishMemoryCardCall(void *, int, int, int *);
int sceMcWrite(int fd, unsigned char *buffer, int size);

/* Writes to an open file of the card; returns the result code of the call. */
int WriteMemoryCardFile(SAVE *save, int fd, void *buffer, int byteCount, int *bytesWritten) {
    return FinishMemoryCardCall(&save->mc, sceMcWrite(fd, (unsigned char *)buffer, byteCount), MEMORY_CARD_CALL_WRITE, bytesWritten);
}

}
