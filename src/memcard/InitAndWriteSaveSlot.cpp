// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
#include "memcard.h"
extern "C" void BuildSlotFilePath(SAVE *, SLOT *, char *);
extern "C" int CreateMemoryCardFile(SAVE *, char *, SLOT *, int);
extern "C" void ResetSaveKeepingOptions(SLOT *, int);
#ifdef VERSION_EU
extern "C" void ValidateSaveData(int *, SLOT *);
extern "C" int g_savedata_3e0ea8;
#endif

/* Resets a slot, keeping the options, and writes it to its file. */
extern "C" int InitAndWriteSaveSlot(SAVE *save, SLOT *slot)
{
    char path[0x50];
#ifdef VERSION_EU
    if (g_savedata_3e0ea8 != 0)
        ValidateSaveData(&g_savedata_3e0ea8, slot);
#endif
    ResetSaveKeepingOptions(slot, 0);
    BuildSlotFilePath(save, slot, path);
    return CreateMemoryCardFile(save, path, slot, sizeof(SAVEDATA));
}

/* PAL only: US has no such function */
#ifdef VERSION_EU
#include "sly2.h"
#include "memcard.h"
extern "C" void BuildSlotFilePath(SAVE *, SLOT *, char *);
extern "C" int CreateMemoryCardFile(SAVE *, char *, SLOT *, int);
extern "C" int OpenMemoryCardFile(SAVE *, const char *, int, int *);
extern "C" int CloseMemoryCardFile(SAVE *, int);

#define CARD_OPEN_READ 1

/* Writes a slot to its file when the card has no such file yet. */
extern "C" int CreateMissingSaveSlot(SAVE *save, SLOT *slot)
{
    char path[0x50];
    BuildSlotFilePath(save, slot, path);
    int cardFile = -1;
    if (OpenMemoryCardFile(save, path, CARD_OPEN_READ, &cardFile) == 0) {
        CloseMemoryCardFile(save, cardFile);
        return 0;
    }
    return CreateMemoryCardFile(save, path, slot, sizeof(SAVEDATA));
}
#endif
