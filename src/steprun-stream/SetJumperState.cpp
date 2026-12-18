// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
#include "vu0inline.h"
#include "ps2inline.h"
// SetJumperState: state switch of a jumper (launch an SO along a ballistic arc).
// Behaviour (case 1, launch): vGrav = pjmpt->vGravity * speed^2; dpos = pjmpr->posTarget - so->palo->pos;
// t = fGuided ? DtSolveJumpLaunch(dpos, vGrav, ...) : pjmpt->dtFlight / speed; t = max(pjmpt->dtMin / speed, t);
// so->SetVelocity(dpos / t - vGrav * t / 2); tLand = now + t; tLand - dtMin / speed stored; when guided,
// predicts the landing point/velocity in the parent frame and registers it, then sets the SO gravity to vGrav.
struct VTSO { char pad[0x118]; short delta; short index; void (*SetVelocity)(void *, QW); };
struct ALOP { char pad[0x70]; QW pos; char pad80[0xA0 - 0x80]; void *pxf; };
struct SO { char pad0[0xC]; VTSO *vptr; char pad10[0x58 - 0x10]; ALOP *paloParent; char pad5C[0x148 - 0x5C]; unsigned long grf; };
struct GUARD { char pad[0x498]; void *pfall; };
struct ASEG { char pad[4]; void *paseg; char pad8[4]; float tSeek2; float tSeek3; float dtFlight; float dtMin; QW vGravity; };
struct ASEGA { char pad[0x40]; float speed; };
struct JMPR {
    char pad0[0x10];
    int js;
    float tState;
    char pad18[8];
    QW vGravity;
    ASEG *pjmpt;
    SO *pso;
    ASEGA *pasega;
    int grfapl;
    QW posTarget;
    float tLand;
    float tPeak;
    void *pvTarget;
    void *pvTarget2;
    int fGuided;
    int fFar;
    int iPredict;
};
extern float g_2dded0[];
extern char D_3DD490[];
extern "C" {
void ApplyAsegToHandle(void *paseg, SO *paloRoot, float tLocal, float svtLocal, int grfapl, ASEGA **ppasega);
int FIsBasicDerivedFrom(void *, int);
void SubscribeLoObject(void *, void *);
void ClearGuardPathMode(void *);
void DisableFallCheck(void *);
void EnableFallCheck(void *);
void EndJumperFlight(JMPR *);
void RecalcSwOxfFilterForObject(char *, SO *);
int func_0012DE58(SO *, ALOP *, int, QW, QW, float);
}
QW GetSoDvGravity(SO *);
void SetSoDvGravity(SO *, QW);
float DtSolveJumpLaunch(QW, QW, float, float, float, float);
void SeekAsega(ASEGA *, int, float, float);
void SetGuardPathTarget(SO *, void *, void *);
QW ConvertXfPos(int, void *, QW);
QW ConvertXfVec(int, void *, QW);

union VU_QUAD { QW q; VECTOR v; };

void SetJumperState(JMPR *pjmpr, int js)
{
    if (js == pjmpr->js)
        return;
    pjmpr->js = js;
    pjmpr->tState = g_2dded0[0];
    switch (js) {
    case 0:
        ApplyAsegToHandle(pjmpr->pjmpt->paseg, pjmpr->pso, 0.0f, 1.0f, pjmpr->grfapl, &pjmpr->pasega);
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
            SO *pso = pjmpr->pso;
            ClearGuardPathMode(pso);
            DisableFallCheck(((GUARD *)pso)->pfall);
        }
        float speed = pjmpr->pasega->speed;
        QW position = pjmpr->pso->paloParent->pos;
        scale = VectorHolderFromFloat(speed * speed);
        QW gravity = pjmpr->pjmpt->vGravity;
        dpos.m_q = VectorSub(pjmpr->posTarget, position);
        vGrav.m_q = VectorScaleX(gravity, scale.m_q);
        float dt;
        if (pjmpr->fGuided != 0) {
            float speedMax;
            float speedMin;
            float ratioMax;
            float ratioMin;
            if (pjmpr->pvTarget != 0 && (FIsBasicDerivedFrom(pjmpr->pvTarget, 0x13) || FIsBasicDerivedFrom(pjmpr->pvTarget, 0xB))) {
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
            dt = pjmpr->pjmpt->dtFlight / speed;
        }
        float dtMin = pjmpr->pjmpt->dtMin / speed;
        dt = dt > dtMin ? dt : dtMin;
        SO *pso = pjmpr->pso;
        VTSO *vtable = pso->vptr;
        char *self = (char *)pso + vtable->delta;
        void (*setVelocity)(void *, QW) = vtable->SetVelocity;
        velocity.m_q = BlendX(VectorHolderFromFloat(1.0f / dt).m_q, dpos.m_q, VectorHolderFromFloat(dt * -0.5f).m_q, vGrav.m_q);
        setVelocity(self, velocity.m_q);
        float tLand = g_2dded0[0] + dt;
        pjmpr->tLand = tLand;
        pjmpr->tPeak = tLand - pjmpr->pjmpt->dtMin / speed;
        if (pjmpr->fGuided != 0) {
            scale = VectorHolderFromFloat(dt);
            vLand.m_q = ScaleAddX(velocity.m_q, vGrav.m_q, scale.m_q);
            QW pos = ConvertXfPos(0, pjmpr->pso->paloParent->pxf, pjmpr->posTarget);
            QW vel = ConvertXfVec(0, pjmpr->pso->paloParent->pxf, vLand.m_q);
            pjmpr->iPredict = func_0012DE58(pjmpr->pso, pjmpr->pso->paloParent, 5, pos, vel, pjmpr->tLand);
            pjmpr->pso->grf |= 0x4000000;
            RecalcSwOxfFilterForObject(D_3DD490, pjmpr->pso);
        }
        SetSoDvGravity(pjmpr->pso, vGrav.m_q);
        break;
    }
    case 2:
        SeekAsega(pjmpr->pasega, 0, pjmpr->pjmpt->tSeek2, 1.0f);
        break;
    case 3:
        SeekAsega(pjmpr->pasega, 0, pjmpr->pjmpt->tSeek3, 1.0f);
        if (pjmpr->pvTarget != 0)
            SetGuardPathTarget(pjmpr->pso, pjmpr->pvTarget, pjmpr->pvTarget2);
        break;
    case 4:
        if (pjmpr->fGuided != 0)
            EndJumperFlight(pjmpr);
        SetSoDvGravity(pjmpr->pso, pjmpr->vGravity);
        if (FIsBasicDerivedFrom(pjmpr->pso, 0x38))
            EnableFallCheck(((GUARD *)pjmpr->pso)->pfall);
        break;
    }
}
