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
#include "clock.h"
#include "sw.h"
extern "C" {
struct BASIC;
int FIsBasicDerivedFrom(BASIC *pbasic, int cidBase);
s32 func_0020A818(ALERT *alert, STEPGUARD *guard);
struct LO;
s128 PosLoWorld(LO *plo);
struct LO;
QW ConvertAloPos(LO *from, LO *to, QW position);
float atan2f(float, float);
struct Arg0_175820;
int func_00175820(Arg0_175820 *pfilter, GEOM *pgeom);
void bevy_camera_follow_push_out(void *, QW, QW, void *, void *, int *, int *);
SO *PsoHitTestLineObjects__FiP6VECTORT1iPP2SOP3LSG(int grf, QW start, QW end, int cpso, SO **apso, LSG *plsg);
void func_0020AB68(void *, void *, void *, QW);
void SetAlertState(ALERT *palert, int nState);
extern SW B_003DD490;
extern CLQ D_FLT_002BE600;
extern LM g_2bbb60;
}
int FCheckLm(LM *, float);
static inline float GEvaluateClq(CLQ *pclq, float g)
{
    return pclq->g0 + g * (pclq->g1 + g * pclq->g2);
}
static inline float GLimitLm(LM *plm, float g)
{
    float gMin = plm->gMin;
    float gMax = plm->gMax;
    if (g < gMin)
        return gMin;
    if (gMax < g)
        return gMax;
    return g;
}
extern "C" NOTICE *PsenseFindNotice(STEPGUARD *pguard, PO *ptarget, void *pknowledge)
{
    if (pguard->paimstate != 0)
        return 0;
    if (!ptarget)
        return 0;
    if (((ptarget->grfo >> 60) & 1) == 0)
        return 0;
    if (g_2dded0.t < pguard->tCooldown)
        return 0;
    if (FIsBasicDerivedFrom(ptarget, CID_PO)) {
        if (ptarget->NAlertLevel() != 0)
            return 0;
    }
    if (pknowledge != 0 && func_0020A818((ALERT *)pknowledge, pguard) == 0)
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
            /* the act's value is used here as a scale on the distances */
            float scale = ((VECTOR *)&((ACT1 *)pguard->field_0xFC4)->posTarget)->x;
            sDistance /= scale;
            sVertical /= scale;
        }
    }
    for (int inotice = 0; inotice < pguard->cfound; inotice++) {
        NOTICE *pnotice = (NOTICE *)pguard->afound[inotice];
        if (pnotice->fEnabled == 0)
            continue;
        if (!FCheckLm(&pnotice->lmDistance, sDistance))
            continue;
        if (!FCheckLm(&pnotice->lmVertical, sVertical))
            continue;
        QW posLocal = ConvertAloPos(0, pguard, posTarget);
        float angle = __builtin_fabsf(atan2f(LaneYInGeneralRegister(posLocal), LaneX(posLocal)));
        float scale = GLimitLm(&g_2bbb60, GEvaluateClq(&D_FLT_002BE600, sDistance));
        if (pnotice->radMax < scale * angle)
            continue;
        void *parg;
        CSTACKFRAME frame;
        if (pnotice->fCheckLine != 0) {
            VECTORQUAD posFrom;
            VECTORQUAD posTo;
            LSG lsg;
            int count, list;
            CStackFrame_Construct(&frame);
            posFrom.q = posGuard;
            posTo.q = posTarget;
            bevy_camera_follow_push_out(&B_003DD490, posGuard, posTarget, (void *)func_00175820, pnotice, &count, &list);
            void *phit = PsoHitTestLineObjects__FiP6VECTORT1iPP2SOP3LSG(0, posFrom.q, posTo.q, count, (SO **)list, &lsg);
            if (phit) {
                int fBlocked = LaneX(SqrtX(SquaredLength(VectorSub(posFrom.q, lsg.apos[0])))) < pnotice->sHitMin;
                if (fBlocked) {
                    CStackFrame_Destructor(&frame, 2);
                    continue;
                }
            }
            CStackFrame_Destructor(&frame, 2);
        }
        {
            CRef ref(1, TAGK_Bool);
            QW mat[4];
            parg = pnotice->field_0x18;
            pguard->HandleSpliceEvent(0x18, 0, 1, (int)&parg, (int)&ref);
            if (ref.m_tagk != TAGK_Bool || ref.m_tag.m_bool == 0) {
                continue;
            }
            if (pnotice->fAlert != 0) {
                void *ppose = ptarget->Slot32(mat);
                func_0020AB68(pguard, pnotice, ppose, mat[3]);
                pnotice = 0;
                if (pknowledge)
                    SetAlertState((ALERT *)pknowledge, 3);
            }
            return pnotice;
        }
    }
    return 0;
}
