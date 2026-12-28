// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
#include "memcard.h"
struct SAVE;

/* the game's card result codes (MapMemoryCardErrorCode) */
enum {
    MEMORY_CARD_OK = 0,
    MEMORY_CARD_SHORT_READ = 8
};

#define CARD_OPEN_READ 1

extern "C" int OpenMemoryCardFile(SAVE *, const char *, int, int *);
extern "C" int ReadMemoryCardFile(SAVE *, int, void *, int, int *);
extern "C" int CloseMemoryCardFile(SAVE *, int);

/* Reads a file of the card, which must hold byteCount bytes. */
int ReadMemcardFile(SAVE *save, const char *path, void *buffer, int byteCount)
{
    OpenCardFile file;
    file.fd = -1;
    int error = OpenMemoryCardFile(save, path, CARD_OPEN_READ, &file.fd);
    if (error != MEMORY_CARD_OK)
        return error;
    error = ReadMemoryCardFile(save, file.fd, buffer, byteCount, &file.byteCount);
    if (error == MEMORY_CARD_OK && file.byteCount != byteCount)
        error = MEMORY_CARD_SHORT_READ;
    CloseMemoryCardFile(save, file.fd);
    return error;
}
