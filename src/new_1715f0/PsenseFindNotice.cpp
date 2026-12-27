// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
#include "ps2inline.h"
#include "vu0inline.h"
#include "cref.h"
#include "po.h"
#include "stackframe.h"
#include "vectorquad.h"
#include "lm.h"
#include "lsg.h"
#include "goalpost.h"
#include "stepguard.h"
#include "clq.h"
#include "act.h"
#include "new_1c90d0_api.h"
struct STEPGUARD;
extern "C" {
int FIsBasicDerivedFrom(void *, int);
int func_0020A818(void *, void *);
QW PosLoWorld(void *);
QW ConvertAloPos(void *, void *, QW);
float atan2f(float, float);
int func_00175820(void);
void bevy_camera_follow_push_out(void *, QW, QW, void *, void *, int *, int *);
void *PsoHitTestLineObjects__FiP6VECTORT1iPP2SOP3LSG(int, QW, QW, int, int, LSG *);
void func_0020AB68(void *, void *, void *, QW);
void SetAlertState(void *, int);
extern char B_003DD490;
extern float g_2dded0;
extern CLQ D_FLT_002BE600;
extern LM g_2bbb60;
}
int FCheckLm(LM *, float);
static inline float Quadratic(CLQ *pcoeffs, float u)
{
    return pcoeffs->g0 + u * (pcoeffs->g1 + u * pcoeffs->g2);
}
static inline float GLimitLm(LM *plm, float g)
{
    float lo = plm->gMin;
    float hi = plm->gMax;
    if (g < lo)
        return lo;
    if (hi < g)
        return hi;
    return g;
}
extern "C" NOTICE *PsenseFindNotice(STEPGUARD *pguard, PO *ptarget, void *pknowledge)
{
    if (pguard->paimstate != 0)
        return 0;
    if (ptarget == 0)
        return 0;
    if (((ptarget->grfo >> 60) & 1) == 0)
        return 0;
    if (g_2dded0 < pguard->tCooldown)
        return 0;
    if (FIsBasicDerivedFrom(ptarget, 0x32)) {
        if (ptarget->NAlertLevel() != 0)
            return 0;
    }
    if (pknowledge != 0 && func_0020A818(pknowledge, pguard) == 0)
        return 0;
    QW posGuard = PosLoWorld(pguard);
    QW posTarget = PosLoWorld(ptarget);
    QW delta = VectorSub(posTarget, posGuard);
    float sVertical = LaneZInGeneralRegister(delta);
    float sDistance = LaneX(SqrtX(SquaredLengthXy(delta)));
    int isetTarget = IsetFromCloneId(*(int *)ptarget->pscope);
    if (isetTarget == IsetFromCloneId(*(int *)pguard->pscope)) {
        if ((unsigned)ptarget < (unsigned)pguard)
            sDistance += 75.0f;
        else
            sDistance += -75.0f;
    }
    if (pguard->mode == 8 || pguard->mode == 0xD) {
        if (pguard->field_0xFC4 != 0) {
            float scale = ((VECTOR *)&((ACT1 *)pguard->field_0xFC4)->posTarget)->x;
            sDistance /= scale;
            sVertical /= scale;
        }
    }
    for (int isense = 0; isense < pguard->cfound; isense++) {
        NOTICE *psense = (NOTICE *)pguard->afound[isense];
        if (psense->fEnabled == 0)
            continue;
        if (!FCheckLm(&psense->lmDistance, sDistance))
            continue;
        if (!FCheckLm(&psense->lmVertical, sVertical))
            continue;
        QW posLocal = ConvertAloPos(0, pguard, posTarget);
        float angle = __builtin_fabsf(atan2f(LaneYInGeneralRegister(posLocal), LaneX(posLocal)));
        float scale = GLimitLm(&g_2bbb60, Quadratic(&D_FLT_002BE600, sDistance));
        if (psense->radMax < scale * angle)
            continue;
        void *parg;
        char frame[0x10];
        if (psense->fCheckLine != 0) {
            VECTORQUAD posFrom;
            VECTORQUAD posTo;
            LSG lsg;
            int count, list;
            CStackFrame_Construct(frame);
            posFrom.q = posGuard;
            posTo.q = posTarget;
            bevy_camera_follow_push_out(&B_003DD490, posGuard, posTarget, (void *)func_00175820, psense, &count, &list);
            void *phit = PsoHitTestLineObjects__FiP6VECTORT1iPP2SOP3LSG(0, posFrom.q, posTo.q, count, list, &lsg);
            if (phit != 0) {
                int fBlocked = LaneX(SqrtX(SquaredLength(VectorSub(posFrom.q, lsg.apos[0])))) < psense->sHitMin;
                if (fBlocked) {
                    CStackFrame_Destructor(frame, 2);
                    continue;
                }
            }
            CStackFrame_Destructor(frame, 2);
        }
        {
            CRef ref(1, TAGK_Bool);
            QW mat[4];
            parg = psense->field_0x18;
            pguard->HandleSpliceEvent(0x18, 0, 1, (int)&parg, (int)&ref);
            if (ref.m_tagk != TAGK_Bool || ref.m_tag.m_bool == 0) {
                continue;
            }
            if (psense->fAlert != 0) {
                void *ppose = ptarget->Slot32(mat);
                func_0020AB68(pguard, psense, ppose, mat[3]);
                psense = 0;
                if (pknowledge != 0)
                    SetAlertState(pknowledge, 3);
            }
            return psense;
        }
    }
    return 0;
}
