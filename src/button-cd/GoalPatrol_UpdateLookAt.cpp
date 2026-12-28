// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
#include "types.h"
#include "goalpatrol.h"
#include "stepguard.h"
#include "stgswitch.h"
#include "so.h"
#include "oxa.h"
#include "jt.h"
#include "geom.h"
#include "sw.h"
#include "clock.h"
#include "lm.h"
#include "vu0inline.h"
#include "vectorops.h"
#include "ps2inline.h"
#include "util_api.h"
#include "util_splice_bif_api.h"
#include "stgswitch_api.h"

/* the target object (class 0x12: InitTarget sets the kinds of attack it takes, src/break-text/InitTarget_file.cpp) */
struct ATTACKTARGET : LO {
    u8 unknown_0x50[0x98];
    /* 0xE8 */ s32 grftak;
    /* 0xEC */ f32 sRadius;
};

extern "C" {
struct PO;
PO *PpoSwFocusBase(SW *psw);
struct LO;
s128 PosLoWorld(LO *plo);
float GRandInRange(float, float);
int FSwHandsOff(SW *);
struct BASIC;
int FIsBasicDerivedFrom(BASIC *pbasic, int cidBase);
struct STEPGUARDVIEW;
void SetGuardAlertObject(struct STEPGUARDVIEW *pguard, struct BASIC *pbasicAlert);
int CploFindSwObjectsByClass(SW *psw, int grffso, int cid, LO *ploContext, int cploMax, LO **aplo);
QW ComputeDirectionFromAngles(float, float, float);
QW ComputePolarOffset(float, float, float);
float atan2f(float, float);
extern SW g_sw;
#ifdef __mips__
extern DL B_003E1450; /* the list at SW+0x3FC0 */
#else
#define B_003E1450 (g_sw.field_0x3FC0)
#endif
extern float g_2bd460;
extern LM g_2bd468;
extern float g_2bd470;
extern float g_2bd474;
extern float g_2bd478;
extern float g_2bd47c;
}

static inline VectorHolder Sum(QW first, QW second)
{
    VectorHolder sum;
    sum.m_q = VectorAdd(first, second);
    return sum;
}

static inline VectorHolder Difference(QW first, QW second)
{
    VectorHolder difference;
    difference.m_q = VectorSub(first, second);
    return difference;
}

/* Moves the guard's look-at object: onto a stage switch near the player that is still to be done, else around the player, or
   behind a moving one. Once the player has kept still long enough, and hands are not off, the guard looks at the player instead
   (in jmpState 0x11 the object goes to the top of the player's hull). */
extern "C" void GoalPatrol_UpdateLookAt(GOALPATROL *pgoal)
{
    JT *pfocus = (JT *)PpoSwFocusBase(&g_sw);
    VectorHolder posFocus;
    posFocus.m_q = PosLoWorld(pfocus);
    VectorHolder posGuard;
    posGuard.m_q = PosLoWorld(pgoal->pstep);
    QW dpos = VectorSub(posFocus.m_q, posGuard.m_q);
    QW velocity = pfocus->GetVelocityVec();
    QW posAim;
    int fMoving = g_2bd460 < LaneX(SqrtX(SquaredLength(velocity)));
    if (fMoving)
        pgoal->tActivate = g_2dded0.t;
    float dt = g_2dded0.t - pgoal->tActivate;
    if (GRandInRange(g_2bd468.gMin, g_2bd468.gMax) < dt && !FSwHandsOff(&g_sw)) {
        if (FIsBasicDerivedFrom(pfocus, CID_JT) && pfocus->jmpState == 0x11) {
            GEOM *pgeom = pfocus->pgeomHull;
            posAim = PosLoWorld(pfocus);
            for (int ipos = 0; ipos < pgeom->shapeWorld.cpos; ipos++) {
                QW pos = pgeom->shapeWorld.apos[ipos];
                if (LaneZInGeneralRegister(posAim) < LaneZInGeneralRegister(pos))
                    posAim = pos;
            }
            goto aim;
        }
        SetGuardAlertObject((struct STEPGUARDVIEW *)pgoal->pstep, pfocus);
        return;
    }
    {
        STGSWITCH *pstg = (STGSWITCH *)B_003E1450.head;
        if (pstg != 0) {
            float sFocus = LaneX(SqrtX(SquaredLengthXy(dpos)));
            do {
                if (!FStgSwitchDone(pstg)) {
                    VectorHolder posTarget;
                    posTarget.m_q = PosLoWorld(pstg);
                    float sRadius = g_2bd478;
                    OXA *poxa = pstg->poxa;
                    if (poxa != 0) {
                        posTarget.m_q = poxa->posCenter;
                        sRadius = poxa->sRadius;
                    }
                    ATTACKTARGET *aptarget[8];
                    int ctarget = CploFindSwObjectsByClass(&g_sw, 1, 0x12, pstg, 8, (LO **)aptarget);
                    int ctargetOn = 0;
                    for (int itarget = 0; itarget < ctarget; itarget++) {
                        ATTACKTARGET *ptarget = aptarget[itarget];
                        if (ptarget->grftak & 0x17E)
                            aptarget[ctargetOn++] = ptarget;
                    }
                    if (ctargetOn != 0) {
                        ATTACKTARGET *ptarget = aptarget[NRandInRange(0, ctargetOn - 1)];
                        posTarget.m_q = PosLoWorld(ptarget);
                        sRadius = ptarget->sRadius;
                    }
                    int fFar = g_2bd478 * g_2bd478 < LaneX(SquaredLength(VectorSub(posTarget.m_q, posFocus.m_q)));
                    if (!fFar) {
                        float radPan = GRandInRange(-3.1415927f, 3.1415927f);
                        float radTilt = GRandInRange(-3.1415927f, 3.1415927f);
                        posTarget = Sum(posTarget.m_q, ComputeDirectionFromAngles(radPan, radTilt, GRandInRange(0.0f, sRadius)));
                        VectorHolder dposTarget = Difference(posTarget.m_q, posGuard.m_q);
                        int fCloser = LaneX(SqrtX(SquaredLengthXy(dposTarget.m_q))) < sFocus;
                        if (fCloser) {
                            posAim = posTarget.m_q;
                            goto aim;
                        }
                        if (__builtin_fabsf(ComputeAngleBetweenVectors(dpos, dposTarget.m_q, 0)) * 57.295776f > g_2bd47c) {
                            posAim = posTarget.m_q;
                            goto aim;
                        }
                    }
                }
                pstg = (STGSWITCH *)pstg->dle.next;
            } while (pstg != 0);
        }
    }
    {
        int fStill = LaneX(SqrtX(SquaredLengthXy(velocity))) < g_2bd460;
        if (fStill) {
            QW dposGuard = VectorSub(posGuard.m_q, posFocus.m_q);
            float rad = atan2f(LaneYInGeneralRegister(dposGuard), LaneX(dposGuard));
            QW pos = PosLoWorld(pfocus);
            posAim = VectorAdd(pos, ComputePolarOffset(GRandInRange(rad - 1.5707964f, rad + 1.5707964f), g_2bd470, g_2bd474));
        } else {
            posAim = ScaleAddX(posFocus.m_q, UnitHolder(HolderOf(velocity)).m_q, VectorHolderFromFloat(-g_2bd470).m_q);
        }
    }
aim:
    PATROLGUARD *pguard = (PATROLGUARD *)pgoal->pstep;
    pguard->ploLookAt->TranslateToPos(posAim);
    SetGuardAlertObject((struct STEPGUARDVIEW *)pgoal->pstep, ((PATROLGUARD *)pgoal->pstep)->ploLookAt);
}
