#include "sly2.h"
#include "types.h"
#include "clock.h"
#include "gadgetobj.h"
#include "geom.h"
#include "oxa.h"
#include "xp.h"
#include "vu0inline.h"

extern "C" {
struct LO;
int FGadgetObjAcceptsStick(void *pgadget, LO *plo);
int FGadgetObjCanStick(GADGETOBJ *);
void QueueSoContactCallback(SO *);
extern float D_002C3C60[];
extern float D_002C42E0;
void HandleGadgetObjXps(GADGETOBJ *pgadget)
{
    QueueSoContactCallback(pgadget);
    if (pgadget->state == 0 && g_2dded0.t - pgadget->field_0x154 < D_002C42E0) return;
    OXA *poxa = pgadget->poxa;
    SO *psoRoot = poxa->owner;
    for (OX *pox = poxa->first; pox != 0; pox = pox->next) {
        for (XP *pxp = pox->pxp; pxp != 0; pxp = pxp->pxpNext) {
            int side = pxp->axpd[0].psoRoot != psoRoot;
            if (pxp->axpd[side].pgeom->pso != pgadget) continue;
            SO *psoOther = pxp->axpd[1 - side].pso;
            if (pxp->kind != 8 && FGadgetObjCanStick(pgadget) != 0 && FGadgetObjAcceptsStick(pgadget, psoOther) != 0) {
                pgadget->field_0x1A0 = (s32)(sptr)psoOther;
                pgadget->field_0x158 = 2;
                const QW &normal = pxp->normal;
                VectorHolder scale = VectorHolderFromMemory(D_002C3C60[side]);
                pgadget->normal = VectorScaleX(normal, scale.m_q);
            } else if (pgadget->state == 0 && pgadget->field_0x158 == -1) {
                pgadget->field_0x158 = 4;
            }
        }
    }
}
}
