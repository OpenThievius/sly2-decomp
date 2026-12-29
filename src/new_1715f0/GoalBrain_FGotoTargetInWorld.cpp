#include "sly2.h"
#include "stepguard.h"
#include "goals.h"
extern "C" u64 GoalBrain_FGotoTargetInWorld(GOALBRAIN *pbrain)
{
    LO *ptarget = ((STEPGUARD *)pbrain->pstep)->ptargetGoto;
    u64 fInWorld = 0;
    if (ptarget)
        fInWorld = (ptarget->grfo >> 60) & 1;
    return fInWorld;
}
