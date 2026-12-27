#include "sly2.h"
#include "rsmg.h"
/* Sets the trigger or untrigger goal of the record of a root object's state machine, adding a record when there is none; returns 0 when
   there is no room for one. */
extern "C" int FAddRsmg__FP4RSMGiPii3OIDN24(void *unused, RSMG *arsmg, int crsmgMax, int *pcrsmg, int fOnTrigger, int oidRoot, int oidSM, int oidGoal)
{
    for (int irsmg = 0; irsmg < *pcrsmg; irsmg++) {
        RSMG *prsmg = &arsmg[irsmg];
        if (prsmg->oidRoot == oidRoot && (prsmg->oidSM == -1 || prsmg->oidSM == oidSM)) {
            if (fOnTrigger != 0)
                prsmg->oidTriggerGoal = oidGoal;
            else
                prsmg->oidUntriggerGoal = oidGoal;
            return 1;
        }
    }
    int irsmgNew = *pcrsmg;
    if (irsmgNew + 1 >= crsmgMax)
        return 0;
    *pcrsmg = irsmgNew + 1;
    RSMG *prsmgNew = (RSMG *)(irsmgNew * sizeof(RSMG) + (sptr)arsmg);
    prsmgNew->oidRoot = oidRoot;
    prsmgNew->oidSM = oidSM;
    if (fOnTrigger != 0) {
        prsmgNew->oidTriggerGoal = oidGoal;
        prsmgNew->oidUntriggerGoal = -1;
    } else {
        prsmgNew->oidUntriggerGoal = oidGoal;
        prsmgNew->oidTriggerGoal = -1;
    }
    return 1;
}
