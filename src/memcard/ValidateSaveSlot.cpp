// SPDX-License-Identifier: GPL-3.0-or-later
#include "sw.h"
#include "memcard.h"
extern SW g_sw;
extern "C" {
void ValidateSaveData(SAVEVARS *, SAVEDATA *);
int ValidateSaveSlot(SAVE *save, SAVESLOT *slot) {
    ValidateSaveData(&g_sw.savevars, &slot->data);
    return 0;
}
}
