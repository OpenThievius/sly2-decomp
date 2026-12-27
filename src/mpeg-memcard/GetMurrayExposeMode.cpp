// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
#include "murray.h"
extern "C" int func_001409B8(MURRAY *);
extern "C" int GetMurrayExposeMode(MURRAY *pmurray)
{
    int mode = func_001409B8(pmurray);
    if (mode == -1) {
        switch (pmurray->state) {
        case MURRAYS_Run:
        case 12:
            return 1;
        case 9:
            return pmurray->field_0x17F4 ? 1 : mode;
        default:
            return -1;
        }
    }
    return mode;
}
