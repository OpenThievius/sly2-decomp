// SPDX-License-Identifier: GPL-3.0-or-later
#ifdef VERSION_EU
#include "sly2.h"
#include "memcard.h"
extern "C" {
int sprintf(char *, const char *, ...);
int OpenMemoryCardFile(SAVE *, const char *, int, int *);
int WriteMemoryCardFile(SAVE *, int, const void *, int, int *);
int CloseMemoryCardFile(SAVE *, int);
int GetMemoryCardIconSize();
extern const u8 g_memoryCardIcon[];
extern const char RO_002A6CB8[]; /* "%s/%s" */
}
extern const char RO_002A6CA0[]; /* "memcard_icon.ico" */

/* the stack allocator's mark: its constructor (0x1AE478) and its destructor (0x1AE4A0) are out of line */
class CStackFrame {
public:
    CStackFrame();
    ~CStackFrame();
};

/* the game's card result codes (MapMemoryCardErrorCode) */
enum {
    MEMORY_CARD_OK = 0,
    MEMORY_CARD_SHORT_WRITE = 7
};

#define CARD_OPEN_CREATE_WRITE 0x202
#define COPY_CHUNK_SIZE 0x1000

static inline int MinInt(int first, int second) { return (first < second) ? first : second; }

/* Writes the icon the executable holds into a directory of the card, a chunk at a time. */
extern "C" int WriteMemoryCardIcon(SAVE *save, const char *directory)
{
    CStackFrame frame;
    char path[0x50];
    sprintf(path, RO_002A6CB8, directory, RO_002A6CA0);
    int cardFile = -1;
    int error = OpenMemoryCardFile(save, path, CARD_OPEN_CREATE_WRITE, &cardFile);
    if (error != MEMORY_CARD_OK)
        return error;
    int offset = 0;
    int bytesLeft = GetMemoryCardIconSize();
    int written;
    int count;
    while ((count = MinInt(COPY_CHUNK_SIZE, bytesLeft)) != 0) {
        error = WriteMemoryCardFile(save, cardFile, &g_memoryCardIcon[offset], count, &written);
        if (error != MEMORY_CARD_OK)
            goto done;
        if (written != count) {
            error = MEMORY_CARD_SHORT_WRITE;
            goto done;
        }
        bytesLeft -= count;
        offset += count;
    }
    error = MEMORY_CARD_OK;
done:
    int closeError = CloseMemoryCardFile(save, cardFile);
    if (error == MEMORY_CARD_OK)
        error = closeError;
    return error;
}
#else
struct SAVE;
extern unsigned RO_002A38E8[]; /* where the icon is on the disc: a movie record */
extern char RO_002A6CA0[];     /* "memcard_icon.ico" */
int WriteMemoryCardKeyedFile(SAVE *save, const char *directory, const unsigned *source, const char *file);
int WriteMemoryCardIcon(SAVE *save, const char *directory)
{
    return WriteMemoryCardKeyedFile(save, directory, RO_002A38E8, RO_002A6CA0);
}
#endif
