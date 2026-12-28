// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
#include "goal.h"
#include "goals.h"
extern "C" {
int func_00209098(void *);
void func_0017B9C0(GOALB2 *);
void func_0017B8B0(GOALB2 *, int);
s32 Goal_FHasActiveLinked(GOAL *goal);
s32 FGoalNoticeDone(struct GOALNOTICE *goal);
}
extern "C" void func_0017BD78(GOALB2 *pgoal)
{
    Goal_Update(pgoal);
    int fCan = func_00209098((void *)pgoal->pstep);
    func_0017B9C0(pgoal);
    while (Goal_FHasActiveLinked(pgoal) == 0) {
        int previousState = pgoal->state;
        switch (previousState) {
        case 0:
            if (fCan != 0)
                func_0017B8B0(pgoal, 2);
            else if (pgoal->ppick != 0)
                func_0017B8B0(pgoal, 1);
            break;
        case 1:
            if (fCan != 0)
                func_0017B8B0(pgoal, 2);
            else if (pgoal->ppick != 0) {
                if (pgoal->ppick != ((GOALNOTICE *)pgoal->pgoalChild)->ptarget) {
                    func_0017B8B0(pgoal, -1);
                    func_0017B8B0(pgoal, 1);
                } else if (FGoalNoticeDone((GOALNOTICE *)pgoal->pgoalChild) != 0)
                    func_0017B8B0(pgoal, 0);
            } else
                func_0017B8B0(pgoal, 0);
            break;
        case 2:
            if (fCan == 0)
                func_0017B8B0(pgoal, 0);
            break;
        }
        if (previousState == pgoal->state)
            break;
    }
}
