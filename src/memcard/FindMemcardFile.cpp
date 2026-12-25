// SPDX-License-Identifier: GPL-3.0-or-later
#include "types.h"
#include "memcard.h"

/* the game's card result codes (McErrorFromResult) */
enum {
    MEMORY_CARD_OK = 0,
    MEMORY_CARD_NOT_FOUND = 14
};

extern "C" int ReadMemcardDirectory(SAVE *, const char *, int, MCFILEINFO *, int *);

/* The directory entry of the one file a path names. */
extern "C" int FindMemcardFile(SAVE *save, const char *path, MCFILEINFO *info)
{
    int foundCount;
    int error = ReadMemcardDirectory(save, path, 1, info, &foundCount);
    if (error)
        return error;
    return foundCount == 1 ? MEMORY_CARD_OK : MEMORY_CARD_NOT_FOUND;
}
