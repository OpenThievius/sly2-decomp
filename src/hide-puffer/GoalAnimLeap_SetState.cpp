// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
#include "ps2inline.h"
#include "vu0inline.h"
#include "clock.h"
#include "jt.h"
#include "xf.h"
#include "phys.h"
#include "act.h"
#include "sw.h"
#include "stepguard.h"
#include "goals.h"
#include "lead.h"
#include "asega.h"

extern "C" void SetXfKind(SO *pso, XF *pxf, int kind);
extern "C" {
void func_0012E460(ACTVAL **);
struct ALO;
struct SO;
void RecalcSwOxfFilterForObject(SW *world, SO *object);
void DiscardSoXps(SO *);
void GoalAnim_SetState(GOALANIM *goal, s32 state);
void func_0017AA78(GOALGRAB *, LEAD *, QW *, QW *);
ACTVAL *func_0012DE58(SO *, XF *, int, float, QW, QW);
struct PO;
PO *PpoSwFocusBase(SW *psw);
struct JOY;
void StartPadRecordPattern(JOY *joy, s32 rumk, f32 duration);
ASEGEVENT *PeaFindAsegLabel(ASEG *, int);
struct ASEGA;
void SeekAsega(ASEGA *pasega, int seek, float dtLocal, float svtLocal);
struct LO;
s128 PosLoWorld(LO *plo);
QW ConvertXfPos(XF *, XF *, QW);
QW ConvertXfVec(XF *, XF *, QW);
extern JOY B_002DFC00;
extern float g_2be6fc;
extern float g_2be700;
extern float D_002BE704;
extern float D_002BE708;
extern QW g_2a2dc0;
}
void SetSoMass(SO *, float);
extern SW B_003DD490;

/* Leaves the old phase (light body, frozen animation), lets go of the target when the leap ends, then enters the new one.
   Phase 0 throws the guard at where the player will be: the horizontal way over the flight time plus an upward speed. */
extern "C" void GoalAnimLeap_SetState(GOALGRAB *pgoal, int state)
{
    if (state == pgoal->phase)
        return;
    switch (pgoal->phase) {
    case -1:
        SetSoMass(pgoal->pstep, g_2be6fc * pgoal->pstep->pphys->field_0xD0);
        break;
    case 3:
        if (state != -1)
            SeekAsega((ASEGA *)pgoal->panimref->pinst, 0, 0.0f, 1.0f);
        break;
    }
    if ((u32)pgoal->phase < 2 && (u32)state >= 2) {
        func_0012E460(&pgoal->pact);
        SetXfKind((SO *)pgoal->pstep, pgoal->pstep->pxfLinear, 2);
        SetXfKind((SO *)pgoal->pstep, pgoal->pstep->pxfAngular, 2);
    }
    int phase = pgoal->phase;
    int drivenBefore = 0;
    if ((u32)(phase - 4) < 2 || phase == 0)
        drivenBefore = 1;
    int drivenAfter = 0;
    if ((u32)(state - 4) < 2 || state == 0)
        drivenAfter = 1;
    if (drivenBefore != drivenAfter) {
        pgoal->phase = state; /* the filter reads the new phase */
        RecalcSwOxfFilterForObject(&B_003DD490, pgoal->pstep);
        DiscardSoXps(pgoal->pstep);
    }
    pgoal->phase = state;
    pgoal->tPhase = g_2dded0.t;
    switch (state) {
    case -1:
        SetSoMass(pgoal->pstep, pgoal->pstep->pphys->field_0xD0 / g_2be6fc);
        GoalAnim_SetState(pgoal, 1);
        break;
    case 0: {
        LEAD lead;
        VECTORQW posAim, vecAim;
        ((JT *)pgoal->psoHeld)->PredictLead(&lead, g_2be700);
        func_0017AA78(pgoal, &lead, &posAim.q, &vecAim.q);
        QW rate = VectorHolderMoveFloat(D_002BE704 / g_2be700).m_q;
        QW posLand = posAim.q;
        QW offset = VectorSub(posLand, PosLoWorld(pgoal->pstep));
        pgoal->pstep->Slot35(BlendX(rate, offset, VectorHolderFromMemory(D_002BE708).m_q, g_2a2dc0));
        XF *pxf = pgoal->pstep->pxfLinear;
        if (pgoal->pact == 0) {
            float tLand = g_2dded0.t + g_2be700;
            QW pos = ConvertXfPos(0, pxf->pxfParent, posAim.q);
            QW vec = ConvertXfVec(0, pxf->pxfParent, vecAim.q);
            pgoal->pact = func_0012DE58(pgoal->pstep, pxf, 0, tLand, pos, vec);
        }
        pgoal->field_0x60 = lead.kind != 0 && ((JT *)pgoal->psoHeld)->field_0x10DC == GOAL_GUARD(pgoal);
        if (GOAL_GUARD(pgoal)->field_0x334) {
            SO *pfocus = PpoSwFocusBase(&B_003DD490);
            if (pfocus && pgoal->psoHeld == pfocus)
                StartPadRecordPattern(&B_002DFC00, 3, 0.15f);
        }
        break;
    }
    case 3: {
        ASEGEVENT *plabel = PeaFindAsegLabel((ASEG *)pgoal->panimref->pdata, 0x3C);
        if (plabel)
            SeekAsega((ASEGA *)pgoal->panimref->pinst, 0, plabel->tLocal, 1.0f);
        break;
    }
    case 4:
    case 5:
        if (pgoal->phase == 4) {
            ASEGEVENT *plabel = PeaFindAsegLabel((ASEG *)pgoal->panimref->pdata, 0x173);
            if (plabel)
                SeekAsega((ASEGA *)pgoal->panimref->pinst, 0, plabel->tLocal, 1.0f);
        }
        break;
    }
}
