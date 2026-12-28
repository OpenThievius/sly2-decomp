#include "types.h"
#include "goals.h"
#include "hitfx.h"
struct Obj;

/* the exported symbol names its parameter type Obj; it is the search goal */
extern "C" QW func_00172760(Obj *pobj)
{
    GOALSEARCH *goal = (GOALSEARCH *)pobj;
    HITFX *phitfx = (HITFX *)goal->pgoalSearch;
    if (phitfx->level == 4 && phitfx->source == (LO *)goal->pstep)
        return phitfx->pos;
    return ((HITFX *)goal->pgoalSearch)->targetPos;
}
