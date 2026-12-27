// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
#include "goal.h"
#include "goals.h"
extern "C" {
void func_001EEF98(GOALB2 *);
int func_00209098(void *);
void func_0017B9C0(GOALB2 *);
void func_0017B8B0(GOALB2 *, int);
int func_001EF0A8(GOALB2 *);
int FGoalNoticeDone(GOALNOTICE *);
}
void func_0017BD78(GOALB2 *pgoal)
{
    func_001EEF98(pgoal);
    int canAlert = func_00209098((void *)pgoal->pstep);
    func_0017B9C0(pgoal);
    while (func_001EF0A8(pgoal) == 0) {
        int previousState = pgoal->state;
        switch (previousState) {
        case 0:
            if (canAlert != 0)
                func_0017B8B0(pgoal, 2);
            else if (pgoal->ppick != 0)
                func_0017B8B0(pgoal, 1);
            break;
        case 1:
            if (canAlert != 0)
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
            if (canAlert == 0)
                func_0017B8B0(pgoal, 0);
            break;
        }
        if (previousState == pgoal->state)
            break;
    }
}
