// SPDX-License-Identifier: GPL-3.0-or-later
#include "memcard.h"

/* the card library's calls, by the number MapMemoryCardErrorCode reads a result with */
enum {
    MEMORY_CARD_CALL_READ = 5
};

extern "C" {

int sceMcRead(int, void *, int);
int FinishMemoryCardCall(void *, int, int, int *);

/* Reads from an open file of the card; returns the result code of the call. */
int ReadMemoryCardFile(SAVE *save, int fd, void *buffer, int byteCount, int *bytesRead) {
    return FinishMemoryCardCall(&save->mc, sceMcRead(fd, buffer, byteCount), MEMORY_CARD_CALL_READ, bytesRead);
}

}
