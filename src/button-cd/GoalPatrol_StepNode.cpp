#include "goalpatrol.h"
extern "C" void GoalPatrol_SetState(GOALPATROL *, int);
extern "C" void GoalPatrol_StepNode(GOALPATROL *pgoal)
{
    int inodeCur = pgoal->inodeCur;
    int kind;
    if (inodeCur < pgoal->inodeTarget) {
        int inodeNew = inodeCur + 1;
        pgoal->inodeCur = inodeNew;
        kind = pgoal->ppath->anode[inodeNew].kind;
    } else {
        kind = pgoal->ppath->anode[inodeCur].kind;
        pgoal->inodeCur = inodeCur - 1;
    }
    switch (kind) {
    case PATHNODEK_Walk:
        GoalPatrol_SetState(pgoal, GOALPATROLSTATE_Walk);
        break;
    case PATHNODEK_Jump:
        GoalPatrol_SetState(pgoal, GOALPATROLSTATE_Jump);
        break;
    }
}
