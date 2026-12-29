// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
#include "memcard.h"
#include "sdk_api.h"
extern "C" {
int FinishMemoryCardCall(void *, int, int, int *);
struct MCDIRENTRY;
void ConvertMemoryCardDirEntry(MCDIRENTRY *entry, MCFILEINFO *info);
int strlen(const char *text);
char *strcpy(char *, const char *);
extern char g_achCardPattern[]; /* the pattern of the last listing, for a call that continues it */
extern char g_adirentryCard[]; /* the entries as the card library writes them */
}

/* the card library's calls, by the number MapMemoryCardErrorCode reads a result with */
enum {
    MEMORY_CARD_CALL_READ_DIRECTORY = 13
};

/* the game's card result codes (MapMemoryCardErrorCode) */
enum {
    MEMORY_CARD_OK = 0,
    MEMORY_CARD_BAD_PATH = 13,
    MEMORY_CARD_TOO_MANY_ENTRIES = 0x25
};

#define CARD_DIRECTORY_MAX_ENTRIES 0x12
#define CARD_DIRECTORY_PATH_MAX 0x40

/* one entry of the listing (ConvertMemoryCardDirEntry.c names its fields) */
struct CardDirectoryEntry { char bytes[0x40]; };

/* Lists the files a pattern names, or with no pattern the next ones of the last listing. */
extern "C" int ListMemoryCardDirectory(SAVE *save, const char *pattern, int maxCount, MCFILEINFO *infos, int *foundCount)
{
    if (maxCount >= CARD_DIRECTORY_MAX_ENTRIES + 1)
        return MEMORY_CARD_TOO_MANY_ENTRIES;
    int continues;
    if (pattern != 0) {
        if ((unsigned)strlen(pattern) > CARD_DIRECTORY_PATH_MAX)
            return MEMORY_CARD_BAD_PATH;
        strcpy(g_achCardPattern, pattern);
        continues = 0;
    } else {
        continues = 1;
        pattern = g_achCardPattern;
    }
    memset(g_adirentryCard, 0, CARD_DIRECTORY_MAX_ENTRIES * sizeof(CardDirectoryEntry));
    MEMCARD *card = &save->mc;
    int callResult = sceMcGetDir(save->port, save->slot, pattern, continues, maxCount, g_adirentryCard);
    int error = FinishMemoryCardCall(card, callResult, MEMORY_CARD_CALL_READ_DIRECTORY, foundCount);
    if (error != MEMORY_CARD_OK)
        return error;
    CardDirectoryEntry *entries = (CardDirectoryEntry *)g_adirentryCard;
    for (int index = 0; index < *foundCount; index++)
        ConvertMemoryCardDirEntry((MCDIRENTRY *)&entries[index], &infos[index]);
    return MEMORY_CARD_OK;
}
