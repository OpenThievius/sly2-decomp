// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
#include "memcard.h"

extern "C" int CreateMemoryCardFile(SAVE *save, const char *path, void *buffer, int byteCount);

/* Writes a slot's save data to its file. */
extern "C" int WriteSaveSlot(SAVE *save, SAVESLOT *slot)
{
    char path[SAVE_PATH_SIZE];
    BuildSlotFilePath(save, slot, path);
    return CreateMemoryCardFile(save, path, slot, sizeof(SAVEDATA));
}
