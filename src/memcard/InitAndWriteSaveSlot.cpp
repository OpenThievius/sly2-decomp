// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
#include "memcard.h"
extern "C" int CreateMemoryCardFile(SAVE *save, const char *path, void *buffer, int byteCount);
extern "C" void ResetSaveKeepingOptions(SAVEDATA *pbSave, int fKeepOptions);
#ifdef VERSION_EU
#include "savevars.h"
extern "C" void ValidateSaveData(SAVEVARS *psavevars, SAVEDATA *psavedata);
extern "C" SAVEVARS g_savedata_3e0ea8;
#endif

/* Resets a slot, keeping the options, and writes it to its file. */
extern "C" int InitAndWriteSaveSlot(SAVE *save, SAVESLOT *slot)
{
    char path[SAVE_PATH_SIZE];
#ifdef VERSION_EU
    if (g_savedata_3e0ea8.crec != 0)
        ValidateSaveData(&g_savedata_3e0ea8, &slot->data);
#endif
    ResetSaveKeepingOptions(&slot->data, 0);
    BuildSlotFilePath(save, slot, path);
    return CreateMemoryCardFile(save, path, slot, sizeof(SAVEDATA));
}

/* PAL only: US has no such function */
#ifdef VERSION_EU
extern "C" int OpenMemoryCardFile(SAVE *, const char *, int, int *);
extern "C" int CloseMemoryCardFile(SAVE *, int);

#define CARD_OPEN_READ 1

/* Writes a slot to its file when the card has no such file yet. */
extern "C" int CreateMissingSaveSlot(SAVE *save, SAVESLOT *slot)
{
    char path[SAVE_PATH_SIZE];
    BuildSlotFilePath(save, slot, path);
    int cardFile = -1;
    if (OpenMemoryCardFile(save, path, CARD_OPEN_READ, &cardFile) == 0) {
        CloseMemoryCardFile(save, cardFile);
        return 0;
    }
    return CreateMemoryCardFile(save, path, slot, sizeof(SAVEDATA));
}
#endif
