// SPDX-License-Identifier: GPL-3.0-or-later
#include "goals.h"
#include "guard.h"
#include "stepguard.h"
#include "jt.h"
#include "xf.h"
#include "phys.h"
#include "act.h"
#include "clock.h"
#include "ps2inline.h"
#include "vu0inline.h"

struct LEAD {
    s32 kind;
    f32 radiusA, radiusB;
    u8 unknown_0xC[4];
    QW posPredicted, velocityHorizontal;
};
extern "C" {
void SetSoMass__FP2SOf(SO *, float);
void SetXfKind(SO *, XF *, int);
void func_0012E460(void *);
void GoalAnim_SetState(GOALANIM *, int);
void RecalcSwOxfFilterForObject(void *, SO *);
void DiscardSoXps(SO *);
void SeekAsega(void *, int, float, float);
float *PeaFindAsegLabel(void *, int);
void func_0017AA78(GOALGRAB *, LEAD *, QW *, QW *);
QW PosLoWorld(LO *);
QW ConvertXfPos(XF *, XF *, QW);
QW ConvertXfVec(XF *, XF *, QW);
ACTVAL *func_0012DE58(float, int, int, int, QW, QW);
void *PpoSwFocusBase(void *);
void TriggerJoyRumbleRumk__FP3JOY4RUMKf(void *, int, float);
extern char B_003DD490[], B_002DFC00[];
extern float g_2be6fc, g_2be700, D_002BE704;
extern int D_002BE708;
extern QW g_2a2dc0;

void GoalAnimLeap_SetState(GOALGRAB *goal, int state)
{
    int previous = goal->phase;
    if (state == previous)
        return;
    SO *guard = (SO *)goal->pstep;
    switch (previous) {
    case -1:
        SetSoMass__FP2SOf(guard, g_2be6fc * guard->pphys->field_0xD0);
        break;
    case 3:
        if (state != -1)
            SeekAsega(goal->panimref->pinst, 0, 0.0f, 1.0f);
        break;
    }
    if ((unsigned)goal->phase < 2 && (unsigned)state >= 2) {
        func_0012E460(&goal->pact);
        guard = (SO *)goal->pstep;
        SetXfKind(guard, guard->pxfLinear, 2);
        guard = (SO *)goal->pstep;
        SetXfKind(guard, guard->pxfAngular, 2);
    }
    previous = goal->phase;
    int wasDriven = previous == 0 || (unsigned)(previous - 4) < 2;
    int isDriven = state == 0 || (unsigned)(state - 4) < 2;
    goal->phase = state;
    if (wasDriven != isDriven) {
        guard = (SO *)goal->pstep;
        RecalcSwOxfFilterForObject(B_003DD490, guard);
        DiscardSoXps((SO *)goal->pstep);
        goal->phase = state;
    }
    goal->tPhase = g_2dded0.t;
    switch (state) {
    case -1:
        guard = (SO *)goal->pstep;
        SetSoMass__FP2SOf(guard, guard->pphys->field_0xD0 / g_2be6fc);
        GoalAnim_SetState(goal, 1);
        return;
    case 0: {
        LEAD lead;
        QW posAim, vecAim;
        ((JT *)goal->psoHeld)->PredictLead(&lead, g_2be700);
        func_0017AA78(goal, &lead, &posAim, &vecAim);
        float inv = D_002BE704 / g_2be700;
        QW pos = PosLoWorld(goal->pstep);
        QW aimed = VectorAdd(VectorScaleX(VectorSub(posAim, pos), VectorFromFloat(inv)),
                             VectorScaleX(g_2a2dc0, VectorFromWord(D_002BE708)));
        guard = (SO *)goal->pstep;
        guard->Slot35(aimed);
        if (goal->pact == 0) {
            float end = g_2dded0.t + g_2be700;
            XF *xf = ((SO *)goal->pstep)->pxfLinear;
            QW posLocal = ConvertXfPos(0, xf->pxfParent, posAim);
            QW vecLocal = ConvertXfVec(0, xf->pxfParent, vecAim);
            goal->pact = func_0012DE58(end, (int)goal->pstep, (int)xf, 0, posLocal, vecLocal);
        }
        goal->field_0x60 = lead.kind != 0 && goal->psoHeld->psoParent == goal->pstep;
        if (((STEPGUARD *)goal->pstep)->field_0x334 && PpoSwFocusBase(B_003DD490) == goal->psoHeld)
            TriggerJoyRumbleRumk__FP3JOY4RUMKf(B_002DFC00, 3, 0.15f);
        return;
    }
    case 3: {
        float *label = PeaFindAsegLabel(goal->panimref->pdata, 0x3C);
        if (label)
            SeekAsega(goal->panimref->pinst, 0, *label, 1.0f);
        return;
    }
    case 4:
    case 5: {
        if (goal->phase != 4)
            return;
        float *label = PeaFindAsegLabel(goal->panimref->pdata, 0x173);
        if (label)
            SeekAsega(goal->panimref->pinst, 0, *label, 1.0f);
        return;
    }
    }
}
}
