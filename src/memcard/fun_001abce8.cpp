// SPDX-License-Identifier: GPL-3.0-or-later
#include "sw.h"
#include "types.h"
extern SW B_003DD490;

#include "memcard.h"





struct SAVEVARS;
struct Bytes8 { s64 v; } __attribute__((packed));

extern "C" {
void CreateMemcardThread__FP7MEMCARDii(MEMCARD *, MCPMFARG);
void SnapshotSaveData(SAVEVARS *, SAVEDATA *);
void StoreAudioModeInSave();
extern Bytes8 g_2a6c88;
void func_001ABCE8(SAVE *save) {
    StoreAudioModeInSave();
    SnapshotSaveData(((SAVEVARS *)&B_003DD490.savevars), &save->pslotCur->data);
    CreateMemcardThread__FP7MEMCARDii(&save->mc, MCPMF_ARG(g_2a6c88));
}
}
