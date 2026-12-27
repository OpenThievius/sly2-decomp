// SPDX-License-Identifier: GPL-3.0-or-later
#include "sw.h"
#include "memcard.h"
extern SW B_003DD490;
extern "C" {
int ValidateSaveData(int *);
int ValidateSaveSlot(SAVE *save, SLOT *slot) {
    ValidateSaveData((int *)&B_003DD490.savevars);
    return 0;
}
}
