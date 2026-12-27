#include "sly2.h"
#include "step.h"
#include "crv.h"
#include "vu0inline.h"
#include "ps2inline.h"
#include "attach.h"
#include "attachpole.h"

/* ATTACH under its own name, so func_00193DE8 keeps its symbol */
struct CRVFOLLOW : ATTACH {};
extern "C" {
extern QW g_2a2db0;
void FindCrvClosestPointFromU(CRV *, QW, float, void *, QW *, QW *, float *, float *);
void GetPathPosFromS(CRV *, float, QW *, QW *);
QW *PmatLoWorld(void *);
QW PosLoWorld(void *);
float SMinCrv(CRV *);
float SMaxCrv(CRV *);
}

void func_00193DE8(CRVFOLLOW *follow)
{
    struct { QW pos; QW tangent; VectorHolder velocity; VectorHolder flip; } l;
    switch (follow->kind) {
    case 4:
        l.pos = PosLoWorld(follow->ptarget);
        follow->pjt->Slot82(0x23, follow->ptarget, l.pos, g_2a2db0, *follow->pjt->ppos);
        break;
    case 3: {
        ATTACHPOLE *pcrv = (ATTACHPOLE *)follow->ptarget;
        int event = 0x22;
        FindCrvClosestPointFromU(pcrv, *follow->pjt->ppos, follow->u, 0, &l.pos, &l.tangent, &follow->u, &follow->value);
        if (pcrv->fSwing == 0 && pcrv->closed == 0) {
            l.velocity.m_q = follow->pjt->GetVelocityVec();
            float speed = LaneX(DotProduct(l.velocity.m_q, l.tangent));
            QW *pmat = PmatLoWorld(follow->pjt);
            float speedGoal = -LaneX(DotProduct(TransformVector(follow->pjt->velGoal, pmat[0], pmat[1], pmat[2]), l.tangent));
            if ((speed < -2.0f || speedGoal < 2.0f) && follow->value < SMinCrv(pcrv) + 50.0f) {
                event = 0x2A;
                GetPathPosFromS(pcrv, SMinCrv(pcrv) + 50.0f, &l.pos, 0);
            } else if ((speed > 2.0f || speedGoal > -2.0f) && SMaxCrv(pcrv) - 50.0f < follow->value) {
                event = 0x2A;
                GetPathPosFromS(pcrv, SMaxCrv(pcrv) - 50.0f, &l.pos, 0);
                l.flip.m_q = VectorFromFloat(-1.0f);
                l.tangent = VectorScaleX(l.tangent, l.flip.m_q);
            }
        }
        follow->pjt->Slot82(event, pcrv, l.pos, l.tangent, *follow->pjt->ppos);
        break;
    }
    }
}
