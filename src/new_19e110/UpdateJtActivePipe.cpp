// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
#include "ps2inline.h"
#include "vu0inline.h"
#include "joy.h"
#include "smp.h"
#include "clock.h"
#include "jtpipe.h"
#include "lm.h"

extern QW g_2a2dd0;
extern QW g_2a2dc0;
extern char D_002BF928[];
extern "C" QW ApproachPointWithRamp(float dt, QW current, QW goal, SMP *smoothing, QW *velocityOut);
struct JMP;
extern "C" void SetJmpState(JMP *pjmp, int kind, int param, void *pvBody);
extern "C" s32 FButtonPressedWithin(struct JOY *pjoy, u32 grfbtn, f32 dt);
extern "C" int GrfbtnVjoyPressedWithin(JOY *pjoy, u32 grfbtn, float dtWithin);
extern "C" void ClearVjoyPresses(char *pvjoy, int grfbtn);
extern "C" void StartBinoc(BINOC *binoc, int mode, void *so, void *blot);
extern "C" int FAsegaGone(ASEGA *pasega);
extern "C" void SetJtPipeState(JTPIPE *ppipe, int state);
struct CRV;
extern "C" float func_001E6728(CRV *pcrv, float s);
extern "C" void GetPathPosFromS(float, PIPE *, QW *, int);
extern "C" QW bevy_player_p14_1c4768(JOY *, QW);
extern "C" void bevy_player_p14_19e110(JTPIPE *, LM *);
float GSmooth(float, float, float, SMP *, float *);
float GModPositive(float, float);
struct CRV;
extern "C" f32 SMaxCrv(struct CRV *crv);
extern "C" void func_001F4BF8(SO *pso);
extern "C" void ReblendAsegbl(ASEGBL *pasegbl);

/* v scaled to unit length, or `fallback` when v is shorter than 0.0001 */
static inline QW NormalizeOr(QW v, QW fallback)
{
    QW length = SqrtX(SquaredLength(v));
    if (LaneX(length) < 0.0001f)
        return fallback;
    return ScaleByReciprocalX(v, length);
}

static inline float GClamp(float g, float lo, float hi)
{
    if (g < lo)
        return lo;
    if (hi < g)
        return hi;
    return g;
}

/* The player's update while on a pipe: the stick picks the direction and the speed, then the position along the pipe moves */
extern "C" void UpdateJtActivePipe(JTPIPE *ppipe)
{
    struct { QW posAhead; QW posBehind; union { QW stick; SMP smp; }; float agLimit[4]; float asvLimit[4]; } l;
    JT *pjt = ppipe->pjt;
    pjt->posOffset = ApproachPointWithRamp(g_2dded0.dt, pjt->posOffset, g_2a2dd0, (SMP *)D_002BF928, 0);
    JOY *pjoy;
    {
        PIPE *ppath = ppipe->ppath;
        pjoy = ppipe->pjt->pjoy;
        if (((ppath->grfo >> 60) & 1) == 0) {
            SetJmpState((JMP *)ppipe->pjt->PvJmp(), 0, 0, 0);
            return;
        }
    }
    if (ppipe->state != JTPIPES_Mount) {
        if (FButtonPressedWithin(pjoy, JOYBTN_Cross, 0.25f)) {
            SetJmpState((JMP *)ppipe->pjt->PvJmp(), 2, 0, 0);
            return;
        }
    }
    if (GrfbtnVjoyPressedWithin(pjoy, JOYBTN_R3, 0.15f)) {
        if (ppipe->pjt->FCanUseGadget(3)) {
            ClearVjoyPresses((char *)pjoy, JOYBTN_R3);
            StartBinoc((BINOC *)ppipe->pjt->PvBinoc(), 0, 0, 0);
        }
    }
    int stateBefore;
    int stateNow;
    do {
        stateBefore = ppipe->state;
        if (stateBefore == JTPIPES_Mount || stateBefore == JTPIPES_Turn) {
            if (FAsegaGone((ASEGA *)ppipe->pjt->field_0x1030))
                SetJtPipeState(ppipe, JTPIPES_Idle);
        }
        stateNow = ppipe->state;
    } while (stateNow != stateBefore);
    if (stateNow == JTPIPES_Mount || stateNow == JTPIPES_Turn)
        return;

    GetPathPosFromS(func_001E6728(ppipe->ppath, ppipe->s + 50.0f), ppipe->ppath, &l.posAhead, 0);
    GetPathPosFromS(func_001E6728(ppipe->ppath, ppipe->s - 50.0f), ppipe->ppath, &l.posBehind, 0);
    QW tangent = GeneralFromVector(NormalizeOr(VectorSub(l.posAhead, l.posBehind), g_2a2dc0));
    float zTangent = LaneZInGeneralRegister(tangent);
    /* on a steep stretch the player faces up the pipe: turn around if he does not */
    if (__builtin_fabsf(zTangent) > 0.5f) {
        if (zTangent > 0.0f) {
            if (ppipe->fReverse != 0) { SetJtPipeState(ppipe, JTPIPES_Turn); return; }
        } else {
            if (ppipe->fReverse == 0) { SetJtPipeState(ppipe, JTPIPES_Turn); return; }
        }
    }
    if (ppipe->uSpeedRecent > 0.4f) {
        if (ppipe->fReverse != 0) {
            if (LaneZInGeneralRegister(tangent) > -0.3f) { SetJtPipeState(ppipe, JTPIPES_Turn); return; }
        }
    }
    if (ppipe->uSpeedRecent < -0.4f) {
        if (ppipe->fReverse == 0) {
            if (LaneZInGeneralRegister(tangent) < 0.3f) { SetJtPipeState(ppipe, JTPIPES_Turn); return; }
        }
    }
    QW screen = bevy_player_p14_1c4768(pjoy, VectorSub(l.posAhead, l.posBehind));
    float xJoy = pjoy->xLeft;
    float yJoy = pjoy->yLeft;
    QW stick = VectorFromFloats3(xJoy, yJoy, 0.0f);
    float uStick = pjoy->uStick;
    l.stick = stick;
    float g = LaneXMoved(DotProduct(screen, stick));
    switch (ppipe->dirStick) {
    case JTPIPESTICK_With:
        if (uStick < 0.25f)
            ppipe->dirStick = JTPIPESTICK_Nil;
        else if (g < -0.7f)
            ppipe->dirStick = JTPIPESTICK_Against;
        break;
    case JTPIPESTICK_Against:
        if (uStick < 0.25f)
            ppipe->dirStick = JTPIPESTICK_Nil;
        else if (g > 0.7f)
            ppipe->dirStick = JTPIPESTICK_With;
        break;
    case JTPIPESTICK_Nil:
        if (uStick > 0.35f) {
            if (g >= 0.0f)
                ppipe->dirStick = JTPIPESTICK_With;
            else
                ppipe->dirStick = JTPIPESTICK_Against;
        }
        break;
    }
    int stateNew = JTPIPES_Nil;
    switch (ppipe->dirStick) {
    case JTPIPESTICK_With:
        stateNew = ppipe->fReverse != 0 ? JTPIPES_SlideBack : JTPIPES_Slide;
        g = uStick;
        break;
    case JTPIPESTICK_Against:
        stateNew = ppipe->fReverse != 0 ? JTPIPES_Slide : JTPIPES_SlideBack;
        g = uStick;
        break;
    case JTPIPESTICK_Nil:
        stateNew = JTPIPES_Idle;
        g = 0.0f;
        break;
    }
    float svTarget;
    if (g > 0.01f) {
        svTarget = (1.0f - g) * ppipe->aent[0].speed + g * ppipe->aent[1].speed;
        if (stateNew == JTPIPES_SlideBack) svTarget = -svTarget;
    } else {
        svTarget = 0.0f;
        stateNew = JTPIPES_Idle;
    }
    if (ppipe->fReverse != 0) svTarget = -svTarget;
    l.smp.svFast = __builtin_fabsf(ppipe->aent[1].speed);
    l.smp.svSlow = 0.0f;
    l.smp.dtFast = 0.2f;
    float dt = g_2dded0.dt;
    ppipe->uSpeedRecent = (-dt * svTarget) / l.smp.svFast + (1.0f - dt) * ppipe->uSpeedRecent;
    if (ppipe->ppath->closed == 0) {
        bevy_player_p14_19e110(ppipe, (LM *)l.agLimit);
        GSmooth(ppipe->s, l.agLimit[0], g_2dded0.dt, &l.smp, &l.asvLimit[0]);
        GSmooth(ppipe->s, l.agLimit[1], g_2dded0.dt, &l.smp, &l.asvLimit[1]);
        svTarget = GClamp(svTarget, -l.asvLimit[1], -l.asvLimit[0]);
    }
    ppipe->sv = -svTarget;
    if (svTarget != 0.0f) {
        ppipe->s = ppipe->s + ppipe->sv * g_2dded0.dt;
        func_001F4BF8(ppipe->pjt);
    }
    if (ppipe->ppath->closed != 0)
        ppipe->s = GModPositive(ppipe->s, SMaxCrv(ppipe->ppath));
    if (__builtin_fabsf(svTarget) < 0.01f) {
        stateNew = JTPIPES_Idle;
    } else {
        g = (__builtin_fabsf(svTarget) - __builtin_fabsf(ppipe->aent[0].speed)) / (__builtin_fabsf(ppipe->aent[1].speed) - __builtin_fabsf(ppipe->aent[0].speed));
        g = GClamp(g, 0.0f, 1.0f);
        ppipe->aent[1].weight = g;
        ppipe->aent[0].weight = 1.0f - g;
        ReblendAsegbl((ASEGBL *)ppipe->pasegSlide);
    }
    SetJtPipeState(ppipe, stateNew);
}
