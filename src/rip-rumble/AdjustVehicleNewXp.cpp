#include "sly2.h"
#include "so.h"
#include "pmfarg.h"
#include "laser.h"
#include "xp.h"
#include "sw.h"
#include "ps2inline.h"
#include "vu0inline.h"
#include "vectorquad.h"

extern SW g_sw;
extern "C" const PMFCONSTANT RO_002A7840;
extern "C" void AdjustSoNewXp(struct SO *pso, struct XP *pxp, int ixpd);
extern "C" int FIsBasicDerivedFrom(BASIC *pbasic, int cidBase);
extern "C" void QueueSwCallbackOnce(void *, SO *, PMFARG, sptr);

extern "C" void AdjustVehicleNewXp(SO *pvehicle, XP *pcontact, int side)
{
    AdjustSoNewXp(pvehicle, pcontact, side);
    SO *plo = pcontact->axpd[1 - side].psoRoot;
    QW normal;
    if (side == 0) {
        normal = pcontact->normal;
    } else {
        VECTORQUAD scale;
        scale.q = VectorFromFloat(-1.0f);
        normal = VectorScaleX(pcontact->normal, scale.q);
    }
    if (FIsBasicDerivedFrom(plo, 0x4D) != 0 || LaneZInGeneralRegister(normal) < 0.7f) {
        pcontact->friction = 0.0f;
        pcontact->bounce = 0.1f;
    } else {
        pcontact->friction = 0.5f;
        pcontact->bounce = 0.1f;
    }
    if (FIsBasicDerivedFrom(plo, 0x6C)) {
        QueueSwCallbackOnce(&g_sw, pvehicle, PMF_ARG(RO_002A7840, RO_002A7840.value), (sptr)plo);
    }
}
