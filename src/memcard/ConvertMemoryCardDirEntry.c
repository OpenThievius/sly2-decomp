/* SPDX-License-Identifier: GPL-3.0-or-later */
#include "types.h"

/* One entry of a memory card directory listing as the card library writes it (the callee of FinishMemoryCardCall's directory read): created and
   modified stamps as seconds..year, a size, attribute bits, and the file name at 0x20. */
typedef struct MCDIRENTRY {
    /* 0x00 */ u8 unknown_0x0;
    /* 0x01 */ u8 createSecond;
    /* 0x02 */ u8 createMinute;
    /* 0x03 */ u8 createHour;
    /* 0x04 */ u8 createDay;
    /* 0x05 */ u8 createMonth;
    /* 0x06 */ u16 createYear;
    /* 0x08 */ u8 unknown_0x8;
    /* 0x09 */ u8 modifySecond;
    /* 0x0A */ u8 modifyMinute;
    /* 0x0B */ u8 modifyHour;
    /* 0x0C */ u8 modifyDay;
    /* 0x0D */ u8 modifyMonth;
    /* 0x0E */ u16 modifyYear;
    /* 0x10 */ s32 size;
    /* 0x14 */ u16 attributes;
    /* 0x16 */ u8 unknown_0x16[0xA];
    /* 0x20 */ char name[0x20];
} MCDIRENTRY;

#include "memcard.h"

void *memset(void *, int, unsigned int);
char *strcpy(char *, const char *);

/* The attribute bits of a directory entry, and the flag bits the game moves them to. Meanings: inference, as in sly1-decomp. */
enum {
    CARD_ATTRIBUTE_READ = 0x1,
    CARD_ATTRIBUTE_WRITE = 0x2,
    CARD_ATTRIBUTE_EXECUTE = 0x4,
    CARD_ATTRIBUTE_PROTECTED = 0x8,
    CARD_ATTRIBUTE_DIRECTORY = 0x20,
    CARD_ATTRIBUTE_CLOSED = 0x80,
    CARD_ATTRIBUTE_PS1 = 0x800,
    CARD_ATTRIBUTE_HIDDEN = 0x1000
};

enum {
    CARD_FILE_READ = 0x1,
    CARD_FILE_WRITE = 0x2,
    CARD_FILE_EXECUTE = 0x4,
    CARD_FILE_PROTECTED = 0x8,
    CARD_FILE_DIRECTORY = 0x10,
    CARD_FILE_CLOSED = 0x20,
    CARD_FILE_PS1 = 0x40,
    CARD_FILE_HIDDEN = 0x80
};

/* Fills the game's record of a file from the card's directory entry. */
void ConvertMemoryCardDirEntry(MCDIRENTRY *entry, MCFILEINFO *info) {
    memset(info, 0, sizeof(MCFILEINFO));
    strcpy(info->name, entry->name);
    info->size = entry->size;
    if (entry->attributes & CARD_ATTRIBUTE_READ) {
        info->flags |= CARD_FILE_READ;
    }
    if (entry->attributes & CARD_ATTRIBUTE_WRITE) {
        info->flags |= CARD_FILE_WRITE;
    }
    if (entry->attributes & CARD_ATTRIBUTE_EXECUTE) {
        info->flags |= CARD_FILE_EXECUTE;
    }
    if (entry->attributes & CARD_ATTRIBUTE_PROTECTED) {
        info->flags |= CARD_FILE_PROTECTED;
    }
    if (entry->attributes & CARD_ATTRIBUTE_DIRECTORY) {
        info->flags |= CARD_FILE_DIRECTORY;
    }
    if (entry->attributes & CARD_ATTRIBUTE_CLOSED) {
        info->flags |= CARD_FILE_CLOSED;
    }
    if (entry->attributes & CARD_ATTRIBUTE_PS1) {
        info->flags |= CARD_FILE_PS1;
    }
    if (entry->attributes & CARD_ATTRIBUTE_HIDDEN) {
        info->flags |= CARD_FILE_HIDDEN;
    }
    info->createMonth = entry->createMonth;
    info->createDay = entry->createDay;
    info->createYear = entry->createYear;
    info->createHour = entry->createHour;
    info->createMinute = entry->createMinute;
    info->createSecond = entry->createSecond;
    info->modifyMonth = entry->modifyMonth;
    info->modifyDay = entry->modifyDay;
    info->modifyYear = entry->modifyYear;
    info->modifyHour = entry->modifyHour;
    info->modifyMinute = entry->modifyMinute;
    info->modifySecond = entry->modifySecond;
}
