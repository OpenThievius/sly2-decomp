#include "vu0inline.h"
#include "ps2inline.h"
#include "sly2.h"
#include "pzo_hide.h"
#include "wkr.h"
#include "expl.h"
extern "C" {
float GRandInRange(float, float);
void Swarm_SetRiderState(SWARM *, SWARMRIDER *, int);
void SendTwoVectorMessage(EXPL *target, unsigned given, ALO *reference, QW direction, QW pos, float scale, float percent);
extern QW g_2a2dc0;
extern QW g_2a2dd0;
extern float D_FLT_002BE8A8;
}
extern "C" int Swarm_FTakeHit(SWARM *pswarm, WKR *pwkr)
{
    if (!(pwkr->flags & 8))
        return 0;
    SWARMRIDER *prider = Swarm_PriderNearest(pswarm, pwkr->pos);
    if (!prider)
        return 1;
    int hp = prider->hp + pwkr->damage;
    prider->hp = hp;
    if (hp > 0) {
        QW cross = CrossProduct(g_2a2dc0, prider->tangent);
        float dot = LaneX(DotProduct(pwkr->vel, cross));
        prider->offsetVelocity = dot * D_FLT_002BE8A8;
        prider->rollVelocity = GRandInRange(-15.0f, 15.0f);
        Swarm_SetRiderState(pswarm, prider, SWARMRIDERSTATE_Hit);
    } else {
        if (pswarm->pexpl)
            SendTwoVectorMessage((EXPL *)pswarm->pexpl, 4, 0, g_2a2dd0, prider->pos, 0.0f, 0.0f);
        Swarm_SetRiderState(pswarm, prider, SWARMRIDERSTATE_Dead);
    }
    return 1;
}
