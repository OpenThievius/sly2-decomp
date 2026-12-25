// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
#include "memcard.h"
extern "C" void BuildSlotFilePath(SAVE *, SLOT *, char *);
extern "C" int CreateMemoryCardFile(SAVE *, char *, SLOT *, int);
extern "C" void ResetSaveKeepingOptions(SLOT *, int);

/* Resets a slot, keeping the options, and writes it to its file. */
extern "C" int InitAndWriteSaveSlot(SAVE *save, SLOT *slot)
{
    char path[0x50];
    ResetSaveKeepingOptions(slot, 0);
    BuildSlotFilePath(save, slot, path);
    return CreateMemoryCardFile(save, path, slot, sizeof(SAVEDATA));
}
