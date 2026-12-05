#include "vu0inline.h"
#include "ps2inline.h"
#include "sly2.h"
struct RIDER { QW pos; QW tangent; char pad[0x4C - 0x20]; int hp; char pad2[0x58 - 0x50]; float vSide; float vRoll; };
struct MSG { char pad[0x10]; int dhp; char pad1[0x20 - 0x14]; QW hitPos; QW hitDir; char pad2[0x44 - 0x40]; unsigned flags; };
struct SWARM { char pad[0x190]; void *pexpl; };
extern "C" {
RIDER *Swarm_PriderNearest(SWARM *, QW);
float GRandInRange(float, float);
void Swarm_SetRiderState(SWARM *, RIDER *, int);
void ExplodeExplParams__FP4EXPLUiP3ALOP6VECTORT3ff(void *, unsigned, void *, QW, QW, float, float);
extern QW g_2a2dc0;
extern QW g_2a2dd0;
extern float D_FLT_002BE8A8;
}
extern "C" int Swarm_FTakeHit(SWARM *pswarm, MSG *pmsg)
{
    if (!(pmsg->flags & 8))
        return 0;
    RIDER *prider = Swarm_PriderNearest(pswarm, pmsg->hitPos);
    if (!prider)
        return 1;
    int hp = prider->hp + pmsg->dhp;
    prider->hp = hp;
    if (hp > 0) {
        QW cross = CrossProduct(g_2a2dc0, prider->tangent);
        float dot = LaneX(DotProduct(pmsg->hitDir, cross));
        prider->vSide = dot * D_FLT_002BE8A8;
        prider->vRoll = GRandInRange(-15.0f, 15.0f);
        Swarm_SetRiderState(pswarm, prider, 1);
    } else {
        if (pswarm->pexpl)
            ExplodeExplParams__FP4EXPLUiP3ALOP6VECTORT3ff(pswarm->pexpl, 4, 0, g_2a2dd0, prider->pos, 0.0f, 0.0f);
        Swarm_SetRiderState(pswarm, prider, 2);
    }
    return 1;
}
