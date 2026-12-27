#include "sly2.h"
#include "lo.h"
extern "C" int FIsBasicDerivedFrom(BASIC *pbasic, int cidBase);
extern "C" void FindCrvClosestPointAll(void *, QW, void *, void *, void *, void *, void *);
extern "C" s128 PosLoWorld(LO *plo);
extern "C" float atan2f(float, float);
extern "C" void GetScriptPose(void *pscript, QW posFrom, LO *plo, QW *ppos, float *prad)
{
    struct { QW pos; float tangent[4]; } l;
    float rad;
    if (plo != 0) {
        if (FIsBasicDerivedFrom(plo, 10)) {
            FindCrvClosestPointAll(plo, posFrom, 0, &l.pos, l.tangent, 0, 0);
            rad = atan2f(l.tangent[1], l.tangent[0]);
        } else {
            l.pos = PosLoWorld(plo);
            rad = atan2f(plo->PmatWorld()->mat[0][1], plo->PmatWorld()->mat[0][0]);
        }
    } else {
        l.pos = posFrom;
        rad = 0.0f;
    }
    if (ppos != 0)
        *ppos = l.pos;
    if (prad != 0)
        *prad = rad;
}
