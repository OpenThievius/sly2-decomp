// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
#include "memcard.h"

extern "C" int sprintf(char *, const char *, ...);

/* The path of a slot's file in the save directory: "save1" to "save3", by the slot's place in the SAVE. */
extern "C" void BuildSlotFilePath(SAVE *save, SAVESLOT *slot, char *path)
{
    int slotNumber = (slot - save->aslot) + 1;
    sprintf(path, "/%s/%s%d", SAVE_DIRECTORY_NAME, "save", slotNumber);
}
