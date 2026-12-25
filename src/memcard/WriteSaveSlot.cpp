// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
#include "memcard.h"

extern "C" void BuildSlotFilePath(SAVE *, SLOT *, char *);
extern "C" int CreateMemoryCardFile(SAVE *, char *, SLOT *, int);

/* Writes a slot's save data to its file. */
extern "C" int WriteSaveSlot(SAVE *save, SLOT *slot)
{
    char path[0x50] __attribute__((aligned(16)));
    BuildSlotFilePath(save, slot, path);
    return CreateMemoryCardFile(save, path, slot, sizeof(SAVEDATA));
}
