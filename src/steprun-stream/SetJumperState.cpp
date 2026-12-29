// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
#include "vu0inline.h"
#include "ps2inline.h"
#include "guard.h"
#include "stepguard.h"
#include "asega.h"
#include "xf.h"
#include "lookat.h"
#include "clock.h"
// SetJumperState: enters a state of a jump, the launch of an SO along a ballistic arc. State 1 launches: the flight time comes from the guided
// launch solver or the animation, at least the shortest one; the SO gets the velocity that lands it on the target and the gravity scaled
// by the square of the animation's rate, and a guided jump aims a look-at at the predicted landing.
struct SW;
extern SW D_3DD490;
extern "C" void SubscribeLoObject(BASIC *plo, BASIC *ploTarget);
extern "C" {
struct ALO;
void ApplyAsegToHandle(ASEG *paseg, ALO *paloRoot, float tLocal, float svtLocal, int grfapl, ASEGA **ppasega);
struct BASIC;
int FIsBasicDerivedFrom(BASIC *pbasic, int cidBase);
struct BASIC;
void ClearGuardPathMode(STEPGUARD *pguard);
void DisableFallCheck(FALLCHECK *);
void EndJumperFlight(JUMPER *);
struct SO;
void RecalcSwOxfFilterForObject(SW *world, SO *object);
struct ACTVAL;
ACTVAL *CreateXfActval(float tGoal, ALO *palo, XF *pxf, int priority, QW posGoal, QW velGoal);
}
extern "C" QW GetSoDvGravity(SO *pso);
extern "C" void SetSoDvGravity(SO *so, QW gravity);
extern "C" float DtSolveJumpLaunch(QW, QW, float, float, float, float);
extern "C" void SeekAsega(ASEGA *, int, float, float);
void SetGuardPathTarget(STEP *, LO *, int);
extern "C" QW ConvertXfPos(XF *pxfFrom, XF *pxfTo, QW pos);
extern "C" QW ConvertXfVec(XF *pxfFrom, XF *pxfTo, QW vec);

extern "C" void SetJumperState(JUMPER *pjumper, int js)
{
    if (js == pjumper->state)
        return;
    pjumper->state = js;
    pjumper->tState = g_2dded0.t;
    switch (js) {
    case 0:
        ApplyAsegToHandle((ASEG *)pjumper->pjumpanim->pobject, (ALO *)pjumper->pso, 0.0f, 1.0f, pjumper->grfapl, &pjumper->pasega);
        SubscribeLoObject(pjumper->pasega, pjumper);
        pjumper->vGravity = GetSoDvGravity(pjumper->pso);
        break;
    case 1: {
        VectorHolder scale;
        VectorHolder dpos;
        VectorHolder vGrav;
        VectorHolder velocity;
        VectorHolder vLand;
        if (FIsBasicDerivedFrom(pjumper->pso, CID_STEPGUARD)) {
            STEP *pso = pjumper->pso;
            ClearGuardPathMode((STEPGUARD *)pso);
            DisableFallCheck(((STEPGUARD *)pso)->pfallcheck);
        }
        float speed = pjumper->pasega->svtLocal;
        QW position = pjumper->pso->pxfLinear->matWorld.row[3];
        scale = VectorHolderFromFloat(speed * speed);
        QW gravity = pjumper->pjumpanim->vGravity;
        dpos.m_q = VectorSub(pjumper->posTarget, position);
        vGrav.m_q = VectorScaleX(gravity, scale.m_q);
        float dt;
        if (pjumper->fTrackTarget != 0) {
            float speedMax;
            float speedMin;
            float ratioMax;
            float ratioMin;
            if (pjumper->ploTarget != 0 && (FIsBasicDerivedFrom(pjumper->ploTarget, 0x13) || FIsBasicDerivedFrom(pjumper->ploTarget, 0xB))) {
                speedMax = 1250.0f;
                ratioMax = 1.1f;
                speedMin = 0.0f;
                ratioMin = 50.0f;
            } else if (pjumper->fFar != 0) {
                speedMax = 1500.0f;
                ratioMax = 1.33f;
                speedMin = -1500.0f;
                ratioMin = -1.33f;
            } else {
                speedMax = 1250.0f;
                ratioMax = 1.1f;
                speedMin = -1250.0f;
                ratioMin = -1.1f;
            }
            dt = DtSolveJumpLaunch(dpos.m_q, vGrav.m_q, speedMax, speedMin, ratioMax, ratioMin);
        } else {
            dt = pjumper->pjumpanim->dtFlight / speed;
        }
        float dtMin = pjumper->pjumpanim->dtMin / speed;
        dt = dt > dtMin ? dt : dtMin;
        STEP *pso = pjumper->pso;
        velocity.m_q = BlendX(VectorHolderFromFloat(1.0f / dt).m_q, dpos.m_q, VectorHolderFromFloat(dt * -0.5f).m_q, vGrav.m_q);
        pso->Slot35(velocity.m_q);
        float tLand = g_2dded0.t + dt;
        pjumper->tLand = tLand;
        pjumper->tLandStart = tLand - pjumper->pjumpanim->dtMin / speed;
        if (pjumper->fTrackTarget != 0) {
            scale = VectorHolderFromFloat(dt);
            vLand.m_q = ScaleAddX(velocity.m_q, vGrav.m_q, scale.m_q);
            QW pos = ConvertXfPos(0, pjumper->pso->pxfLinear->pxfParent, pjumper->posTarget);
            QW vel = ConvertXfVec(0, pjumper->pso->pxfLinear->pxfParent, vLand.m_q);
            pjumper->plookat = (LOOKATGOAL *) CreateXfActval(pjumper->tLand, (ALO *)pjumper->pso, pjumper->pso->pxfLinear, 5, pos, vel);
            pjumper->pso->grfso |= 0x4000000;
            RecalcSwOxfFilterForObject(&D_3DD490, pjumper->pso);
        }
        SetSoDvGravity(pjumper->pso, vGrav.m_q);
        break;
    }
    case 2:
        SeekAsega(pjumper->pasega, 0, pjumper->pjumpanim->tSeek2, 1.0f);
        break;
    case 3:
        SeekAsega(pjumper->pasega, 0, pjumper->pjumpanim->tSeek3, 1.0f);
        if (pjumper->ploTarget != 0)
            SetGuardPathTarget(pjumper->pso, pjumper->ploTarget, pjumper->fFacing);
        break;
    case 4:
        if (pjumper->fTrackTarget != 0)
            EndJumperFlight(pjumper);
        SetSoDvGravity(pjumper->pso, pjumper->vGravity);
        if (FIsBasicDerivedFrom(pjumper->pso, CID_STEPGUARD))
            EnableFallCheck(((STEPGUARD *)pjumper->pso)->pfallcheck);
        break;
    }
}
