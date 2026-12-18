// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
#include "vu0inline.h"
#include "ps2inline.h"
#include "guard.h"
#include "stepguard.h"
#include "asega.h"
#include "xf.h"
#include "lookat.h"
// SetJumperState: state switch of a jumper (launch an SO along a ballistic arc).
// Behaviour (case 1, launch): vGrav = pjmpt->vGravity * speed^2; dpos = pjmpr->posTarget - so->palo->pos;
// t = fGuided ? DtSolveJumpLaunch(dpos, vGrav, ...) : pjmpt->dtFlight / speed; t = max(pjmpt->dtMin / speed, t);
// so->SetVelocity(dpos / t - vGrav * t / 2); tLand = now + t; tLand - dtMin / speed stored; when guided,
// predicts the landing point/velocity in the parent frame and registers it, then sets the SO gravity to vGrav.
extern float g_2dded0[];
extern char D_3DD490[];
extern "C" {
void ApplyAsegToHandle(void *paseg, STEP *paloRoot, float tLocal, float svtLocal, int grfapl, ASEGA **ppasega);
int FIsBasicDerivedFrom(void *, int);
void SubscribeLoObject(void *, void *);
void ClearGuardPathMode(void *);
void DisableFallCheck(FALLCHECK *);
void EnableFallCheck(FALLCHECK *);
void EndJumperFlight(JUMPER *);
void RecalcSwOxfFilterForObject(char *, STEP *);
int func_0012DE58(STEP *, XF *, int, QW, QW, float);
}
QW GetSoDvGravity(STEP *);
void SetSoDvGravity(STEP *, QW);
float DtSolveJumpLaunch(QW, QW, float, float, float, float);
void SeekAsega(ASEGA *, int, float, float);
void SetGuardPathTarget(STEP *, LO *, int);
QW ConvertXfPos(int, void *, QW);
QW ConvertXfVec(int, void *, QW);

union VU_QUAD { QW q; VECTOR v; };

void SetJumperState(JUMPER *pjmpr, int js)
{
    if (js == pjmpr->state)
        return;
    pjmpr->state = js;
    pjmpr->tState = g_2dded0[0];
    switch (js) {
    case 0:
        ApplyAsegToHandle(pjmpr->pjumpanim->pobject, pjmpr->pso, 0.0f, 1.0f, pjmpr->grfapl, &pjmpr->pasega);
        SubscribeLoObject(pjmpr->pasega, pjmpr);
        pjmpr->vGravity = GetSoDvGravity(pjmpr->pso);
        break;
    case 1: {
        VectorHolder scale;
        VectorHolder dpos;
        VectorHolder vGrav;
        VectorHolder velocity;
        VectorHolder vLand;
        if (FIsBasicDerivedFrom(pjmpr->pso, 0x38)) {
            STEP *pso = pjmpr->pso;
            ClearGuardPathMode(pso);
            DisableFallCheck(((STEPGUARD *)pso)->pfallcheck);
        }
        float speed = pjmpr->pasega->svtLocal;
        QW position = pjmpr->pso->pxfLinear->matWorld.row[3];
        scale = VectorHolderFromFloat(speed * speed);
        QW gravity = pjmpr->pjumpanim->vGravity;
        dpos.m_q = VectorSub(pjmpr->posTarget, position);
        vGrav.m_q = VectorScaleX(gravity, scale.m_q);
        float dt;
        if (pjmpr->fTrackTarget != 0) {
            float speedMax;
            float speedMin;
            float ratioMax;
            float ratioMin;
            if (pjmpr->ploTarget != 0 && (FIsBasicDerivedFrom(pjmpr->ploTarget, 0x13) || FIsBasicDerivedFrom(pjmpr->ploTarget, 0xB))) {
                speedMax = 1250.0f;
                ratioMax = 1.1f;
                speedMin = 0.0f;
                ratioMin = 50.0f;
            } else if (pjmpr->fFar != 0) {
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
            dt = pjmpr->pjumpanim->dtFlight / speed;
        }
        float dtMin = pjmpr->pjumpanim->dtMin / speed;
        dt = dt > dtMin ? dt : dtMin;
        STEP *pso = pjmpr->pso;
        velocity.m_q = BlendX(VectorHolderFromFloat(1.0f / dt).m_q, dpos.m_q, VectorHolderFromFloat(dt * -0.5f).m_q, vGrav.m_q);
        pso->Slot35(velocity.m_q);
        float tLand = g_2dded0[0] + dt;
        pjmpr->tLand = tLand;
        pjmpr->tLandStart = tLand - pjmpr->pjumpanim->dtMin / speed;
        if (pjmpr->fTrackTarget != 0) {
            scale = VectorHolderFromFloat(dt);
            vLand.m_q = ScaleAddX(velocity.m_q, vGrav.m_q, scale.m_q);
            QW pos = ConvertXfPos(0, pjmpr->pso->pxfLinear->pxfParent, pjmpr->posTarget);
            QW vel = ConvertXfVec(0, pjmpr->pso->pxfLinear->pxfParent, vLand.m_q);
            pjmpr->plookat = (LOOKATGOAL *) func_0012DE58(pjmpr->pso, pjmpr->pso->pxfLinear, 5, pos, vel, pjmpr->tLand);
            pjmpr->pso->grfso |= 0x4000000;
            RecalcSwOxfFilterForObject(D_3DD490, pjmpr->pso);
        }
        SetSoDvGravity(pjmpr->pso, vGrav.m_q);
        break;
    }
    case 2:
        SeekAsega(pjmpr->pasega, 0, pjmpr->pjumpanim->tSeek2, 1.0f);
        break;
    case 3:
        SeekAsega(pjmpr->pasega, 0, pjmpr->pjumpanim->tSeek3, 1.0f);
        if (pjmpr->ploTarget != 0)
            SetGuardPathTarget(pjmpr->pso, pjmpr->ploTarget, pjmpr->fFacing);
        break;
    case 4:
        if (pjmpr->fTrackTarget != 0)
            EndJumperFlight(pjmpr);
        SetSoDvGravity(pjmpr->pso, pjmpr->vGravity);
        if (FIsBasicDerivedFrom(pjmpr->pso, 0x38))
            EnableFallCheck(((STEPGUARD *)pjmpr->pso)->pfallcheck);
        break;
    }
}
