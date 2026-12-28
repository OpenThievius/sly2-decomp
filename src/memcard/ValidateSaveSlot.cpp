// SPDX-License-Identifier: GPL-3.0-or-later
#include "sw.h"
#include "memcard.h"
extern SW g_sw;
extern "C" {
int ValidateSaveData(int *);
int ValidateSaveSlot(SAVE *save, SLOT *slot) {
    ValidateSaveData((int *)&g_sw.savevars);
    return 0;
}
}
