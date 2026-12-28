// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
#include "stepguard.h"
#include "goals.h"
#include "phys.h"
#include "link.h"
extern "C" void Goal_Activate(GOAL *pgoal);
struct LO;
extern "C" s128 PosLoWorld(LO *plo);
extern "C" int FFindPathzoneCrv(void *, QW, QW, void *);
extern "C" void func_0017C550(GOALB3 *pgoal, int state);

extern "C" void func_0017BF08(GOALB3 *pgoal)
{
    Goal_Activate(pgoal);
    STEPGUARD *pguard = (STEPGUARD *)((GOALB3 *)pgoal)->pstep;
    if (pguard->grf & 4) {
        PHYS *pphys = pguard->pphys;
        LINK *plink = 0;
        if (pphys != 0)
            plink = pphys->plink;
        void *ppathzone = 0;
        if (plink != 0)
            ppathzone = plink->zone;
        QW posFrom = PosLoWorld(pguard);
        QW posTo = PosLoWorld(((GOALB3 *)pgoal)->pstep);
        FFindPathzoneCrv(ppathzone, posFrom, posTo, ((GOALB3 *)pgoal)->pstep->pcrv);
        func_0017C550(pgoal, 1);
    } else {
        func_0017C550(pgoal, 0);
    }
}
