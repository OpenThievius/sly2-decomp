#include "sly2.h"
#include "ps2inline.h"
#include "vu0inline.h"
struct XF { char pad[0xB0]; QW vecB0; QW vecC0; int unkD0; int pad2[3]; int unkE0; };
struct ACT { char pad[8]; XF *pxf; char pad2[0x14]; QW vec; };
extern "C" void ActivateAct(ACT *);
extern "C" QW g_2a2da0;

extern "C" void func_0012E120(ACT *pact)
{
    ActivateAct(pact);
    QW *pdefault = &g_2a2da0;
    pact->pxf->vecB0 = pact->vec;
    pact->pxf->vecC0 = pact->vec;
    QW direction = VectorFromQuad(pact->pxf->vecC0);
    QW length = SqrtX(SquaredLength(direction));
    if (LaneX(length) < 0.0001f) {
        pact->pxf->vecC0 = *pdefault;
    } else {
        pact->pxf->vecC0 = ScaleByReciprocalX(direction, length);
    }
    pact->pxf->unkD0 = VectorWordX(length);
    pact->pxf->unkE0 = 0;
}
