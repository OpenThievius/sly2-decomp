#include "types.h"
#include "ps2inline.h"
#include "vu0inline.h"
#include "jt.h"

struct STEPGUARD;

extern "C" {
int FIsBasicDerivedFrom(void *pobject, int bifk);
QW PosLoWorld(void *pobject);
}

extern float D_002BCC7C;
extern float D_002BCC80;
extern float D_002BCC84;
extern float D_002BCC88;
extern float D_002BCC8C;
extern float D_002BCC90;

/* 1 when the focus target is within range of the jt in the xy plane and its z offset is inside the dead zone */
extern "C" int FJtInFocusRange(JT *pjt, int fWide)
{
    if (pjt->focusMode != 4 || pjt->focusKind == 3)
        return 0;
    float range;
    if (FIsBasicDerivedFrom(pjt->pguardBest, 0x3A))
        range = D_002BCC7C;
    else
        range = D_002BCC80;
    float dzLow = D_002BCC84;
    float dzHigh = D_002BCC88;
    if (fWide) {
        range += D_002BCC8C;
        dzLow -= D_002BCC90;
        dzHigh += D_002BCC90;
    }
    QW posTarget = VectorFromQuad(PosLoWorld(pjt->pguardBest));
    QW posJt = VectorFromQuad(PosLoWorld(pjt));
    QW delta = VectorSub(posTarget, posJt);
    QW squares = SquaredLengthXy(delta);
    float horizontal = LaneX(SqrtX(squares));
    float deltaZ = ((float *)&delta)[2];
    int result = 0;
    if (horizontal < range && dzLow < deltaZ && deltaZ < dzHigh)
        result = 1;
    return result;
}
