#include "sly2.h"
#include "types.h"
#include "clock.h"
#include "gadgetobj.h"
#include "geom.h"
#include "oxa.h"
#include "xp.h"
#include "vu0inline.h"

extern "C" {
int FGadgetObjAcceptsStick(GADGETOBJ *, SO *);
int FGadgetObjCanStick(GADGETOBJ *);
void func_001F4F10(SO *);
extern float D_002C3C60[];
extern float D_002C42E0;
void HandleGadgetObjXps(GADGETOBJ *gadget)
{
    func_001F4F10(gadget);
    if (gadget->state == 0 && g_2dded0.t - gadget->field_0x154 < D_002C42E0) return;
    OXA *poxa = gadget->poxa;
    SO *psoRoot = poxa->owner;
    for (OX *pox = poxa->first; pox != 0; pox = pox->next) {
        for (XP *pxp = pox->pxp; pxp != 0; pxp = pxp->pxpNext) {
            int side = pxp->axpd[0].psoRoot != psoRoot;
            if (pxp->axpd[side].pgeom->pso != gadget) continue;
            SO *psoOther = pxp->axpd[1 - side].pso;
            if (pxp->kind != 8 && FGadgetObjCanStick(gadget) != 0 && FGadgetObjAcceptsStick(gadget, psoOther) != 0) {
                gadget->field_0x1A0 = (s32)(sptr)psoOther;
                gadget->field_0x158 = 2;
                const QW &normal = pxp->normal;
                VectorHolder scale = VectorHolderFromMemory(D_002C3C60[side]);
                gadget->normal = VectorScaleX(normal, scale.m_q);
            } else if (gadget->state == 0 && gadget->field_0x158 == -1) {
                gadget->field_0x158 = 4;
            }
        }
    }
}
}
