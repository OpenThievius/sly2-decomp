// SPDX-License-Identifier: GPL-3.0-or-later
#include "sw.h"
#include "types.h"
#include "memcard.h"
#include "savevars.h"

extern SW g_sw;

extern "C" {
void StoreAudioModeInSave();
extern MCPMFCONSTANT D_002A6C90;
/* Snapshots the game into the current slot and starts the save job (SaveCurrentSlotAndFiles). */
void func_001ABD40(SAVE *save) {
    StoreAudioModeInSave();
    SnapshotSaveData(&g_sw.savevars, &save->pslotCur->data);
    StartBackgroundJob(&save->mc, MCPMF_ARG(D_002A6C90));
}
}
