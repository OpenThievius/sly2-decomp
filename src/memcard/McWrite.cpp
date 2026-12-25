// SPDX-License-Identifier: GPL-3.0-or-later
#include "types.h"
#include "memcard.h"

/* the card library's calls, by the number McErrorFromResult reads a result with */
enum {
    MEMORY_CARD_CALL_WRITE = 6
};

extern "C" {
int McSync(void *, int, int, int *);
int sceMcWrite(int, void *, int);

/* Returns McSync's result: retail leaves it in $v0 for the caller (load_file_from_disc reads it). */
int McWrite(SAVE *save, int fd, void *buffer, int byteCount, int *bytesWritten) {
    return McSync(&save->mc, sceMcWrite(fd, buffer, byteCount), MEMORY_CARD_CALL_WRITE, bytesWritten);
}

}
