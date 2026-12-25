// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
#include "memcard.h"
extern "C" void BuildSlotFilePath(SAVE *, SLOT *, char *);
extern "C" int CheckMemoryCardFileExists(SAVE *, const char *, MCFILEINFO *);
int ReadMemcardFile(SAVE *, char *, void *, int);

/* the game's card result codes (MapMemoryCardErrorCode) */
enum {
    MEMORY_CARD_OK = 0,
    MEMORY_CARD_NOT_A_SAVE = 20,
    MEMORY_CARD_BAD_SAVE = 28
};

/* the flag bits of MCFILEINFO this file tests (ConvertMemoryCardDirEntry.c) */
enum {
    CARD_FILE_EXECUTE = 0x4,
    CARD_FILE_DIRECTORY = 0x10,
    CARD_FILE_PS1 = 0x40,
    CARD_FILE_HIDDEN = 0x80
};

/* Reads a slot's file when it is an ordinary file of a save's size. */
int ReadSaveSlot(SAVE *save, SLOT *slot)
{
    char path[0x50];
    int error;
    memset(slot, 0, sizeof(SLOT));
    BuildSlotFilePath(save, slot, path);
    error = CheckMemoryCardFileExists(save, path, &slot->info);
    if (error != MEMORY_CARD_OK)
        return error;
    if ((slot->info.flags & (CARD_FILE_EXECUTE | CARD_FILE_DIRECTORY | CARD_FILE_PS1 | CARD_FILE_HIDDEN)) != CARD_FILE_EXECUTE)
        return MEMORY_CARD_NOT_A_SAVE;
    if (slot->info.size != sizeof(SAVEDATA))
        return MEMORY_CARD_BAD_SAVE;
    return ReadMemcardFile(save, path, slot, sizeof(SAVEDATA));
}
