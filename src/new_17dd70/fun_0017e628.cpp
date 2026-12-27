#include "sly2.h"
#include "goals.h"
extern "C" GOAL *func_00205438(STEP *, int);
struct LO;
extern "C" QW PosLoWorld(LO *plo);
extern "C" QW func_001C1EC0(void*, QW);
extern "C" void func_0017E628(GOALFOLLOWROUTE *pgoal)
{
    GOALJUMP *pjump = (GOALJUMP *)func_00205438(pgoal->pstep, GOALCID_Jump);
    pjump->fTrackTarget = 1;
    GOALTARGET *pwaypoint = &pgoal->proute->awaypoint[pgoal->index];
    pjump->posTarget = func_001C1EC0(pwaypoint, PosLoWorld((LO *)pgoal->pstep));
    pjump->Activate();
}
