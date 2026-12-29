#include "sly2.h"
#include "step.h"
#include "crv.h"
#include "vu0inline.h"
#include "ps2inline.h"
#include "attach.h"
#include "attachpole.h"
struct CONSTR;

/* ATTACH under its own name, so HoldJtOnAttach keeps its symbol */
struct CRVFOLLOW : ATTACH {};
/* how near an end of a fixed pole the player is stopped */
#define POLE_END_MARGIN 50.0f
extern "C" {
extern QW g_2a2db0;
void FindCrvClosestPointFromU(struct CRV *pcrv, QW pos, float u, struct CONSTR *pconstr, QW *pposClosest, QW *pnormTangentClosest, float *pu, float *ps);
void GetPathPosFromS(struct CRV *pcrv, QW *ppos, QW *pnormTangent, f32 s);
MATRIX4 *PmatLoWorld(LO *plo);
struct LO;
s128 PosLoWorld(LO *plo);
f32 SMinCrv(struct CRV *crv);
f32 SMaxCrv(struct CRV *crv);
}

/* Hands the player the place on what he is attached to (Slot82); near an end of a fixed pole, depending on his speed and goal
   velocity along it, holds him POLE_END_MARGIN inside that end. */
extern "C" void HoldJtOnAttach(CRVFOLLOW *pattach)
{
    struct { QW pos; QW tangent; VectorHolder velocity; VectorHolder negate; } l;
    switch (pattach->kind) {
    case 4:
        l.pos = PosLoWorld(pattach->ptarget);
        pattach->pjt->Slot82(0x23, pattach->ptarget, l.pos, g_2a2db0, *pattach->pjt->ppos);
        break;
    case 3: {
        ATTACHPOLE *ppole = (ATTACHPOLE *)pattach->ptarget;
        int event = 0x22;
        FindCrvClosestPointFromU(ppole, *pattach->pjt->ppos, pattach->u, 0, &l.pos, &l.tangent, &pattach->u, &pattach->value);
        if (ppole->fSwing == 0 && ppole->closed == 0) {
            l.velocity.m_q = pattach->pjt->GetVelocityVec();
            float speed = LaneX(DotProduct(l.velocity.m_q, l.tangent));
            MATRIX4 *pmat = PmatLoWorld(pattach->pjt);
            float speedGoal = -LaneX(DotProduct(TransformVector(pattach->pjt->velGoal, pmat->row[0], pmat->row[1], pmat->row[2]), l.tangent));
            if ((speed < -2.0f || speedGoal < 2.0f) && pattach->value < SMinCrv(ppole) + POLE_END_MARGIN) {
                event = 0x2A;
                GetPathPosFromS(ppole, &l.pos, 0, SMinCrv(ppole) + POLE_END_MARGIN);
            } else if ((speed > 2.0f || speedGoal > -2.0f) && SMaxCrv(ppole) - POLE_END_MARGIN < pattach->value) {
                event = 0x2A;
                GetPathPosFromS(ppole, &l.pos, 0, SMaxCrv(ppole) - POLE_END_MARGIN);
                l.negate.m_q = VectorFromFloat(-1.0f);
                l.tangent = VectorScaleX(l.tangent, l.negate.m_q);
            }
        }
        pattach->pjt->Slot82(event, ppole, l.pos, l.tangent, *pattach->pjt->ppos);
        break;
    }
    }
}
