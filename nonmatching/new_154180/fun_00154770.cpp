#include "sly2.h"
#include "ps2inline.h"
#include "vu0inline.h"
extern "C" {
int FIsBasicDerivedFrom(void *, int);
QW PosLoWorld(void *);
QW *PmatLoWorld(void *);
}

extern "C" int func_00154770(char *psensor, char *plo)
{
    if (!FIsBasicDerivedFrom(plo, 0x34))
        return 0;
    if (*(int *)(plo + 0x4CC) == -1)
        return 0;
    VectorHolder offset;
    VectorHolder posPlayer;
    posPlayer.m_q = PosLoWorld(plo);
    QW posSensor = PosLoWorld(psensor);
    offset.m_q = VectorSub(posPlayer.m_q, posSensor);
    switch (*(int *)(plo + 0x4C8)) {
    case 0:
    case 0xd: {
        int nHeld;
        if (FIsBasicDerivedFrom(*(char **)(plo + 0x4D4), 0xC)) {
            nHeld = *(int *)(*(char **)(plo + 0x4D4) + 0x194);
        } else if (FIsBasicDerivedFrom(*(char **)(plo + 0x4D4), 0x22)) {
            nHeld = *(int *)(*(char **)(plo + 0x4D4) + 0xE4);
        } else {
            return *(int *)(*(char **)(plo + 0x4D4) + 0xE4) == 0;
        }
        if (nHeld != 0)
            return 0;
        QW *pmat = PmatLoWorld(plo);
        float gFront = LaneX(DotProduct(offset.m_q, pmat[0]));
        bool fBehind = gFront <= 0.0f;
        bool fFlag = false;
        if (*(int *)(plo + 0x4C8) == 0)
            fFlag = *(int *)(plo + 0x1040) == 0;
        return fBehind != fFlag;
    }
    case 1:
        return *(int *)(plo + 0x4CC) == 0;
    case 2:
        return 1;
    case 8:
        return (unsigned)(*(int *)(plo + 0x4CC) - 9) < 2u;
    default:
        return 0;
    }
}
