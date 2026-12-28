// SPDX-License-Identifier: GPL-3.0-or-later
#include "murray.h"

extern "C" int GetMurrayMode(MURRAY *pmurray)
{
    switch (pmurray->state) {
    case MURRAYS_Stand: return 0;
    case MURRAYS_Carry: return 0;
    case MURRAYS_Jump: return 1;
    case MURRAYS_Attach: return 2;
    case MURRAYS_Zap: return 3;
    case 16: return 4;
    case 17: return 5;
    case 18: return 6;
    case 19: return 7;
    case MURRAYS_Pipe: return 8;
    }
    return -1;
}
