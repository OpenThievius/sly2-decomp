// SPDX-License-Identifier: GPL-3.0-or-later
#include "bentley.h"
struct ATTACH;
extern "C" int func_00194640(ATTACH *, int);
struct JT;
extern "C" int FInvulnerableJt(JT *pjt, int grf);
extern "C" int FInvulnerableBentley(BENTLEY *pbentley, int grfjt)
{
    if (pbentley->state != 3) {
        if (pbentley->state == 0xD && grfjt == 0x4000)
            return 1;
    } else if (func_00194640((ATTACH *)pbentley->PvAttach(), grfjt) != 0) {
        return 1;
    }
    return FInvulnerableJt(pbentley, grfjt);
}
