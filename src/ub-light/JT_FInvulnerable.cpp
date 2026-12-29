// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly.h"
#include "sly2.h"
struct JT;
extern "C" int FInvulnerableJt(JT *pjt, int grf);
struct ATTACH;
extern "C" int func_00194640(ATTACH *, int);
extern "C" int JT_FInvulnerable(SLY *self, int grftak)
{
    switch (self->jts) {
    case 3: case 8: case 21: case 22:
        if (grftak == 0x4000)
            return 1;
        break;
    case 7:
        if (func_00194640((ATTACH *)self->PvAttach(), grftak) != 0)
            return 1;
        break;
    }
    return FInvulnerableJt(self, grftak);
}
