// SPDX-License-Identifier: GPL-3.0-or-later
#include "stepguard.h"
#include "goals.h"
#include "sly2.h"
#include "so.h"
#include "oxa.h"
extern "C" int FIgnoreSoIntersection(SO *a, SO *b);
extern "C" s32 FIsGuardInSgs(struct STEPGUARD *pguard, s32 sgs);
extern "C" GOAL *GoalStack_PgoalFind(GOALSTACK *, int);
extern "C" int IMax(int, int);
extern "C" int NGuardIgnoreIntersection(STEPGUARD *pguard, SO *pso)
{
    int result = FIgnoreSoIntersection(pguard, pso);
    if (FIsGuardInSgs(pguard, 7)) {
        if (!pso->FIsLocked())
            result = IMax(result, 1);
    } else if (FIsGuardInSgs(pguard, 0x17)) {
        GOALGRAB *pgoal = (GOALGRAB *)GoalStack_PgoalFind(pguard->pgoalstack(), GOALCID_Grab);
        if (pso->poxa == pgoal->psoHeld->poxa) {
            switch (pgoal->phase) {
            case 0:
            case 4:
            case 5:
                result = IMax(result, 1);
                break;
            }
        }
    }
    return result;
}
