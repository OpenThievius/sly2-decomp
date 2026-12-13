#include "sly2.h"
#include "step.h"
#include "crv.h"
#include "vu0inline.h"
#include "ps2inline.h"

struct PATHCRV : CRV {
    u8 unknown_0x180[0x3C];
    /* 0x1BC */ s32 field_0x1BC;
};
struct CRVFOLLOW {
    /* 0x00 */ STEP *pstep;
    u8 unknown_0x4[4];
    /* 0x08 */ s32 mode;
    u8 unknown_0xC[8];
    /* 0x14 */ PATHCRV *pcrv;
    u8 unknown_0x18[4];
    /* 0x1C */ f32 u;
    /* 0x20 */ f32 s;
};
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
    switch (follow->mode) {
    case 4:
        l.pos = PosLoWorld(follow->pcrv);
        follow->pstep->Slot82(0x23, follow->pcrv, l.pos, g_2a2db0, *follow->pstep->ppos);
        break;
    case 3: {
        PATHCRV *pcrv = follow->pcrv;
        int event = 0x22;
        FindCrvClosestPointFromU(pcrv, *follow->pstep->ppos, follow->u, 0, &l.pos, &l.tangent, &follow->u, &follow->s);
        if (pcrv->field_0x1BC == 0 && pcrv->closed == 0) {
            l.velocity.m_q = follow->pstep->GetVelocityVec();
            float speed = LaneX(DotProduct(l.velocity.m_q, l.tangent));
            QW *pmat = PmatLoWorld(follow->pstep);
            float speedGoal = -LaneX(DotProduct(TransformVector(follow->pstep->velGoal, pmat[0], pmat[1], pmat[2]), l.tangent));
            if ((speed < -2.0f || speedGoal < 2.0f) && follow->s < SMinCrv(pcrv) + 50.0f) {
                event = 0x2A;
                GetPathPosFromS(pcrv, SMinCrv(pcrv) + 50.0f, &l.pos, 0);
            } else if ((2.0f < speed || -2.0f < speedGoal) && SMaxCrv(pcrv) - 50.0f < follow->s) {
                event = 0x2A;
                GetPathPosFromS(pcrv, SMaxCrv(pcrv) - 50.0f, &l.pos, 0);
                l.flip.m_q = VectorFromFloat(-1.0f);
                l.tangent = VectorScaleX(l.tangent, l.flip.m_q);
            }
        }
        follow->pstep->Slot82(event, pcrv, l.pos, l.tangent, *follow->pstep->ppos);
        break;
    }
    }
}
