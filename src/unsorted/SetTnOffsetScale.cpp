#include "tn.h"
#include "tnfn.h"
extern "C" void SetTnOffsetScale(TN *ptn, float g)
{
    ((TNFN *)ptn->pstepCurrent)->offsetScale[0] = ((TNFN *)ptn->pstepCurrent)->offsetScale[1] = g;
    ((TNFN *)ptn->pstepCurrent)->offsetScale[2] = 1.0f;
}
