#include "sly2.h"
#include "ps2inline.h"
#include "vu0inline.h"

#include "pzo_hide.h"
#include "jt.h"

struct LO;
extern "C" s128 PosLoWorld(LO *plo);
extern "C" QW *PmatLoWorld(void *);
extern "C" float atan2f(float, float);

extern "C" void AttachFlat_GetPosFromParam(ATTACHFLAT *attach, JT *pjt, QW *ppos, float *pheading)
{
    float reach = 0.0f;
    if (attach->fNoReach == 0)
        reach = pjt->field_0x103C;
    QW axis = *PmatLoWorld(attach);
    if (ppos) {
        QW center = PosLoWorld((LO *)attach);
        QW offset = VectorSub(center, pjt->posLocal);
        VectorHolder reachVector = VectorHolderFromFloat(reach);
        *ppos = ScaleAddX(offset, axis, reachVector.m_q);
    }
    if (pheading) {
        float angle = atan2f(LaneYInGeneralRegister(axis), LaneX(axis));
        if (pjt->field_0x1040 == 1)
            angle += 3.1415927f;
        *pheading = angle;
    }
}
