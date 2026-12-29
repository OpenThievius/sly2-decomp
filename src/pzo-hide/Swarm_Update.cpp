// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
#include "clock.h"
#include "cm.h"
#include "pzo_hide.h"

extern "C" void UpdateSo(SO *);
struct CRV;
extern "C" f32 SMaxCrv(struct CRV *crv);
struct LO;
extern "C" s128 PosLoWorld(LO *plo);
struct CONSTR;
extern "C" void FindCrvClosestPointAll(CRV *pcrv, QW pos, CONSTR *pconstr, QW *pposClosest, QW *pnormTangentClosest, float *pu, float *ps);
extern "C" void FindCrvClosestPointFromS(CRV *pcrv, QW pos, float s, CONSTR *pconstr, QW *pposClosest, QW *pnormTangentClosest, float *pu, float *ps);
extern "C" float GRandInRange(float, float);
extern "C" float ApproachValueClampingVelocity(float, float, float, float, SMPA *, float *);
struct CRV;
extern "C" void GetPathPosFromS(struct CRV *pcrv, QW *ppos, QW *pnormTangent, f32 s);
extern "C" void SwarmGroup_UpdateTargets(void *, SWARMGROUP *);
extern "C" void Swarm_UpdateRiderState(SWARM *pswarm, void *prider);
extern "C" SO *g_2dfb80;
extern "C" SMPA g_smpaSwarmRider;
extern "C" float D_FLT_002BE898;
extern "C" float D_FLT_002BE89C;
extern "C" float D_FLT_002BE8A0;
extern "C" float D_FLT_002BE8A4;

/* One step of a velocity under an acceleration, and of the position by the mean of the old and new velocities */
static inline void IntegrateVelocity(float *px, float *pv, float accel, float dt)
{
    float v = *pv;
    float vNew = v + dt * accel;
    *pv = vNew;
    float vMean = (v + vNew) * 0.5f;
    *px += dt * vMean;
}

extern "C" void Swarm_Update(SWARM *pswarm)
{
    UpdateSo(pswarm);
    if (pswarm->active == 0)
        return;
    for (int igroup = 0; igroup < pswarm->cgroup; igroup++) {
        SWARMGROUP *pgroup = &pswarm->agroup[igroup];
        CRV *pcrv = pgroup->pcrv;
        QW tangent;
        SMaxCrv(pcrv);
        if (g_2dded0.t > pgroup->timer) {
            FindCrvClosestPointAll(pcrv, PosLoWorld(g_2dfb80), 0, 0, &tangent, 0, &pgroup->target);
            float t = g_2dded0.t;
            pgroup->timer = t + GRandInRange(0.5f, 0.75f);
        } else {
            FindCrvClosestPointFromS(pcrv, PosLoWorld(g_2dfb80), pgroup->target, 0, 0, &tangent, 0, &pgroup->target);
        }
        SwarmGroup_UpdateTargets(pswarm, pgroup);
        for (SWARMRIDER *prider = (SWARMRIDER *)pgroup->dl.head; prider; prider = (SWARMRIDER *)prider->dle.next) {
            prider->s = ApproachValueClampingVelocity(prider->s, prider->v, prider->sGoal, g_2dded0.dt, &g_smpaSwarmRider, &prider->v);
            GetPathPosFromS(pcrv, &prider->pos, &prider->tangent, prider->s);
            float accelOffset = D_FLT_002BE898 * prider->offset + D_FLT_002BE89C * prider->offsetVelocity;
            float accelRoll = D_FLT_002BE8A0 * prider->roll + D_FLT_002BE8A4 * prider->rollVelocity;
            IntegrateVelocity(&prider->offset, &prider->offsetVelocity, accelOffset, g_2dded0.dt);
            /* the roll's step moves the offset too: roll itself is only read here */
            IntegrateVelocity(&prider->offset, &prider->rollVelocity, accelRoll, g_2dded0.dt);
            Swarm_UpdateRiderState(pswarm, prider);
        }
    }
}
