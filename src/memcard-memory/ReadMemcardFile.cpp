// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
struct SAVE;

/* the game's card result codes (McErrorFromResult) */
enum {
    MEMORY_CARD_OK = 0,
    MEMORY_CARD_SHORT_READ = 8
};

#define CARD_OPEN_READ 1

/* a file's descriptor and the bytes its last call moved */
struct OpenCardFile { int fd; int bytesRead; };
int McOpenFile(SAVE *, const char *, int, int *);
int McRead(SAVE *, int, void *, int, int *);
int McClose(SAVE *, int);

/* Reads a file of the card, which must hold byteCount bytes. */
int ReadMemcardFile(SAVE *save, const char *path, void *buffer, int byteCount)
{
    OpenCardFile file;
    file.fd = -1;
    int error = McOpenFile(save, path, CARD_OPEN_READ, &file.fd);
    if (error != MEMORY_CARD_OK)
        return error;
    error = McRead(save, file.fd, buffer, byteCount, &file.bytesRead);
    if (error == MEMORY_CARD_OK && file.bytesRead != byteCount)
        error = MEMORY_CARD_SHORT_READ;
    McClose(save, file.fd);
    return error;
}
