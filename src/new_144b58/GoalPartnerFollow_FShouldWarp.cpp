#include "sly2.h"
#include "jt.h"
#include "phys.h"
#include "goals.h"
#include "pathzone.h"
#include "link.h"
extern "C" {
PATHZONE *GoalPartnerFollow_PpathzoneTarget(GOALPARTNERFOLLOW *);
struct BASIC;
int FIsBasicDerivedFrom(BASIC *pbasic, int cidBase);
struct LO;
s128 PosLoWorld(LO *plo);
int FPosFreeInPathzone(PATHZONE *, QW, int);
int FFindSurfaceAlongUp(float sStart, float sEnd, QW *ppos, s64 fSteepOk, void *pfnFilter);
}
extern "C" int GoalPartnerFollow_FShouldWarp(GOALPARTNERFOLLOW *pgoal)
{
    PATHZONE *pzone = GoalPartnerFollow_PpathzoneTarget(pgoal);
    if (pzone == 0)
        return 0;
    PHYS *pphys = pgoal->pstep->pphys;
    LINK *plink = 0;
    if (pphys)
        plink = pphys->plink;
    PATHZONE *pzoneSelf = 0;
    if (plink)
        pzoneSelf = plink->zone;
    if (pzone == pzoneSelf)
        return 0;
    if (pzone->oid == 0x2CA)
        return 0;
    if (FIsBasicDerivedFrom(pgoal->ploLeader, CID_JT)) {
        if (((JT *)pgoal->ploLeader)->jmpState != -1)
            return 0;
    }
    QW pos = PosLoWorld(pgoal->ploLeader);
    if (FPosFreeInPathzone(pzone, pos, 0)) {
        if (FFindSurfaceAlongUp(100.0f, -150.0f, &pos, 0, 0)) {
            pgoal->posWarp = pos;
            return 1;
        }
    }
    return 0;
}
