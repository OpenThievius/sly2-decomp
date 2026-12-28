// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
struct SAVE;

/* the game's card result codes (MapMemoryCardErrorCode) */
enum {
    MEMORY_CARD_OK = 0,
    MEMORY_CARD_SHORT_WRITE = 7
};

#define CARD_OPEN_CREATE_WRITE 0x202

/* a file's descriptor and the bytes its last call moved */
struct OpenCardFile { int fd; int bytesWritten; };
extern "C" int OpenMemoryCardFile(SAVE *, const char *, int, int *);
extern "C" int WriteMemoryCardFile(SAVE *, int, void *, int, int *);
extern "C" int CloseMemoryCardFile(SAVE *, int);

/* Creates a file of the card and writes the whole of it. */
extern "C" int CreateMemoryCardFile(SAVE *save, const char *path, void *buffer, int byteCount)
{
    OpenCardFile file;
    file.fd = -1;
    int error = OpenMemoryCardFile(save, path, CARD_OPEN_CREATE_WRITE, &file.fd);
    if (error != MEMORY_CARD_OK)
        return error;
    error = WriteMemoryCardFile(save, file.fd, buffer, byteCount, &file.bytesWritten);
    if (error == MEMORY_CARD_OK && file.bytesWritten != byteCount)
        error = MEMORY_CARD_SHORT_WRITE;
    CloseMemoryCardFile(save, file.fd);
    return error;
}
