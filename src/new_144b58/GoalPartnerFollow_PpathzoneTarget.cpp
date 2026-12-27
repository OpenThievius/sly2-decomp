// SPDX-License-Identifier: GPL-3.0-or-later
#include "goals.h"
#include "so.h"
#include "phys.h"
#include "link.h"

struct PATHZONE;

extern "C" {
struct BASIC;
int FIsBasicDerivedFrom(BASIC *pbasic, int cidBase);
struct LO;
s128 PosLoWorld(LO *plo);
PATHZONE *PpathzoneFindPos(QW pos, int flag);

PATHZONE *GoalPartnerFollow_PpathzoneTarget(GOALPARTNERFOLLOW *pgoal)
{
    if (FIsBasicDerivedFrom(pgoal->ploLeader, CID_SO) != 0) {
        PHYS *pphys = ((SO *)pgoal->ploLeader)->pphys;
        LINK *plink = 0;
        if (pphys != 0) {
            plink = pphys->plink;
        }
        if (plink != 0) {
            return plink->zone;
        }
        return 0;
    }
    return PpathzoneFindPos(PosLoWorld(pgoal->ploLeader), 1);
}
}
