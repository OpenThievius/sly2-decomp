// SPDX-License-Identifier: GPL-3.0-or-later
#include "sw.h"
#include "types.h"
#include "memcard.h"

extern SW B_003DD490;
struct SAVEVARS;
/* a pointer to member function (MCPMF) as retail loads it: eight unaligned bytes */
struct CallbackConstant { s64 v; } __attribute__((packed));

extern "C" {
void CreateMemcardThread__FP7MEMCARDii(MEMCARD *, MCPMFARG);
void SnapshotSaveData(SAVEVARS *, SAVEDATA *);
void StoreAudioModeInSave();
extern CallbackConstant g_2a6c88;
/* Snapshots the game into the current slot and starts the autosave job (func_001ABBE0). */
void func_001ABCE8(SAVE *save) {
    StoreAudioModeInSave();
    SnapshotSaveData((SAVEVARS *)&B_003DD490.savevars, &save->pslotCur->data);
    CreateMemcardThread__FP7MEMCARDii(&save->mc, MCPMF_ARG(g_2a6c88));
}
}
