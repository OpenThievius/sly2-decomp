// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
#include "murray.h"
extern "C" int FInvulnerableJt(JT *, int);
struct ATTACH;
extern "C" int func_00194640(ATTACH *, int);
extern "C" int FInvulnerableMurray(MURRAY *pmurray, int grftak)
{
    switch (pmurray->state) {
    case MURRAYS_Pipe:
        if (grftak == 0x4000)
            return 1;
        break;
    case MURRAYS_CarryThrow:
        return 1;
    case MURRAYS_Attach:
        if (func_00194640((ATTACH *)pmurray->PvAttach(), grftak) != 0)
            return 1;
        break;
    }
    return FInvulnerableJt(pmurray, grftak);
}
