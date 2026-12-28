#include "goalpatrol.h"
extern "C" void func_0014AE38(GOALPATROL *, int);
extern "C" void func_0014AD70(GOALPATROL *pgoal)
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
        func_0014AE38(pgoal, GOALPATROLSTATE_Walk);
        break;
    case PATHNODEK_Jump:
        func_0014AE38(pgoal, GOALPATROLSTATE_Jump);
        break;
    }
}
