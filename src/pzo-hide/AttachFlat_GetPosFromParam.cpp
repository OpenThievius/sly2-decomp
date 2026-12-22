#include "sly2.h"
#include "ps2inline.h"
#include "vu0inline.h"

struct Alo { char pad0[0x10C]; int fNoReach; };
struct Jt { char pad0[0x240]; QW grab; char pad250[0xDEC]; float reach; int flipped; };

extern "C" QW PosLoWorld(Alo *);
extern "C" QW *PmatLoWorld(Alo *);
extern "C" float atan2f(float, float);

extern "C" void AttachFlat_GetPosFromParam(Alo *alo, Jt *jt, QW *ppos, float *pheading)
{
    float reach = 0.0f;
    if (alo->fNoReach == 0)
        reach = jt->reach;
    QW axis = *PmatLoWorld(alo);
    if (ppos) {
        QW center = PosLoWorld(alo);
        QW offset = VectorSub(center, jt->grab);
        VectorHolder reachVector = VectorHolderFromFloat(reach);
        *ppos = ScaleAddX(offset, axis, reachVector.m_q);
    }
    if (pheading) {
        float angle = atan2f(LaneYInGeneralRegister(axis), LaneX(axis));
        if (jt->flipped == 1)
            angle = angle + 3.1415927f;
        *pheading = angle;
    }
}
