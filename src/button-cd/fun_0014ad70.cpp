#include "goalpatrol.h"
extern "C" void func_0014AE38(GOALPATROL *, int);
void func_0014AD70(GOALPATROL *goal)
{
    int inodeCur = goal->inodeCur;
    int kind;
    if (inodeCur < goal->inodeTarget) {
        int inodeNew = inodeCur + 1;
        goal->inodeCur = inodeNew;
        kind = goal->ppath->anode[inodeNew].kind;
    } else {
        kind = goal->ppath->anode[inodeCur].kind;
        goal->inodeCur = inodeCur - 1;
    }
    switch (kind) {
    case 0:
        func_0014AE38(goal, 1);
        break;
    case 1:
        func_0014AE38(goal, 2);
        break;
    }
}
