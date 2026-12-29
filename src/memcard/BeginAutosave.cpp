// SPDX-License-Identifier: GPL-3.0-or-later
#include "sw.h"
#include "types.h"
#include "memcard.h"
#include "savevars.h"

extern SW g_sw;

extern "C" {
void StoreAudioModeInSave();
extern MCPMFCONSTANT g_2a6c88;
/* Snapshots the game into the current slot and starts the autosave job (SaveCurrentSlot). */
void BeginAutosave(SAVE *save) {
    StoreAudioModeInSave();
    SnapshotSaveData(&g_sw.savevars, &save->pslotCur->data);
    StartBackgroundJob(&save->mc, MCPMF_ARG(g_2a6c88));
}
}
