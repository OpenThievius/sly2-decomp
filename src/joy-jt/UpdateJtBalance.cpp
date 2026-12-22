// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
#include "ps2inline.h"
#include "vu0inline.h"
#include "sly.h"
#include "so.h"
#include "xf.h"
#include "act.h"
#include "crv.h"
#include "clq.h"
#include "clock.h"
#include "goals.h"

struct SMPA;

/* a rail: a curve with the word at 0x1BC (set: the player leans into its turns) */
struct RAIL : CRV {
    u8 unknown_0x180[0x3C];
    /* 0x1BC */ s32 fLean;
};
/* the object a surface stands for: its word at 0x4C */
struct SURFACEBASE {
    u8 unknown_0x0[0x4C];
    /* 0x4C */ LO *plo;
};
extern "C" {
extern QW g_2a2dd0;
extern QW g_2a2dc0;
extern float g_2bf2d0;
extern float g_2bf2d4;
extern float g_2bf2d8;
extern float g_2bf2dc;
extern float g_2bf2e0;
extern float g_2bf300;
extern CLQ g_2bf310;
extern SMPA D_002BF320;
extern CLQ g_2bf330;
extern LM g_2bbb60;
int FLookatInList(ACTADJ *);
int bevy_player_p15_binoc_active(SLY *);
void SetActadjOffset(ACTADJ *, QW);
QW PosLoWorld(LO *);
void EvaluateCrvFromU(CRV *, f32, QW *, QW *);
f32 SMinCrv(CRV *);
f32 SMaxCrv(CRV *);
f32 GModPositive__Fff(f32, f32);
void GetPathPosFromS(CRV *, f32, QW *, QW *);
f32 SProjectVector__FP6VECTORT0(QW vector, QW axis, QW *palong, QW *pacross);
f32 GSmoothA__FffffP4SMPAPf(f32, f32, f32, f32, SMPA *, f32 *);
void ReblendAsegbl(ASEGBL *);
QW VelocityXfAtPos(XF *, int, QW);
}

static inline float GEvaluateClq(CLQ *pclq, float g)
{
    return pclq->g0 + g * (pclq->g1 + g * pclq->g2);
}

static inline float GLimit(float g, float gMin, float gMax)
{
    if (g < gMin)
        return gMin;
    if (gMax < g)
        return gMax;
    return g;
}

static inline float GLimitLm(LM *plm, float g)
{
    return GLimit(g, plm->gMin, plm->gMax);
}

// steer-ok: GMin and GMax keep the operands of the min and max in order (matching.md "Register allocation"); same form as HitFx_GIntensity's GMin
#ifdef __mips__
static inline float GMin(float a, float b) { return a <? b; }
static inline float GMax(float a, float b) { return a >? b; }
#else
static inline float GMin(float a, float b) { return a < b ? a : b; } /* host: clang has no <? and >? */
static inline float GMax(float a, float b) { return a > b ? a : b; }
#endif

static inline float GMin3(float a, float b, float c)
{
    if (a < b && a < c)
        return a;
    if (b < c)
        return b;
    return c;
}

static inline void SetVector(VECTORQW *pvec, float x, float y, float z)
{
    pvec->f[0] = x;
    pvec->f[1] = y;
    pvec->f[2] = z;
}

/* v in the frame of the rotation *pmat */
static inline QW RotateIntoMatrix(const MATRIX3Q *pmat, QW v)
{
    return RowDots(pmat->row[0], pmat->row[1], pmat->row[2], v);
}

static inline QW Normalize(QW v)
{
    return ScaleByReciprocalX(v, SqrtX(DotProduct(v, v)));
}

/* UpdateJtBalance: the look-at offsets that keep the player's balance on what he stands on or hangs from: against its velocity, and on a rail
   the lean into the turn ahead, which blends the three rail animations */
extern "C" void UpdateJtBalance(SLY *self)
{
    VECTORQW dvel;
    VECTORQW pos;
    LO *plo = 0;
    dvel.q = g_2a2dd0;
    if (self->alookat[0] == 0 || FLookatInList(self->alookat[0]) == 0)
        return;
    if (bevy_player_p15_binoc_active(self)) {
        SetActadjOffset(self->alookat[0], g_2a2dd0);
        SetActadjOffset(self->alookat[1], g_2a2dd0);
        SetActadjOffset(self->alookat[2], g_2a2dd0);
        return;
    }
    switch (self->jts) {
    case 0:
        if (self->psoSurface)
            plo = ((SURFACEBASE *)self->psoSurface)->plo;
        break;
    case 7:
        if (self->field_0x4CC == 0) {
            switch (self->attachKind) {
            case 4:
                plo = (LO *)self->field_0x4D4;
                pos.q = PosLoWorld(plo);
                break;
            case 3: {
                VECTORQW tangent;
                CRV *pcrv = (CRV *)self->field_0x4D4;
                EvaluateCrvFromU(pcrv, self->uAttach, &pos.q, &tangent.q);
                plo = pcrv;
                if (((RAIL *)pcrv)->fLean) {
                    VECTORQW velNow;
                    VECTORQW velAhead;
                    tangent.q = Normalize(tangent.q);
                    float speed = LaneXInGeneralRegister(DotProduct(self->GetVelocityVec(), tangent.q));
                    velNow.q = VectorScaleX(tangent.q, VectorHolderFromFloat(speed).m_q);
                    float s = self->valueAttach + speed * g_2bf2d0;
                    float sMax = SMaxCrv(pcrv);
                    if (pcrv->closed) {
                        s = GModPositive__Fff(s, sMax);
                    } else {
                        float sMin = SMinCrv(pcrv);
                        s = GLimit(s, sMin, sMax);
                    }
                    GetPathPosFromS(pcrv, s, 0, &tangent.q);
                    velAhead.q = VectorScaleX(Normalize(tangent.q), VectorHolderFromFloat(speed).m_q);
                    dvel.q = VectorSub(velAhead.q, velNow.q);
                    if (self->pasegblAttachLean) {
                        VECTORQW side;
                        side.q = Normalize(CrossProduct(g_2a2dc0, tangent.q));
                        float lean = GLimit(SProjectVector__FP6VECTORT0(dvel.q, side.q, 0, &dvel.q) / g_2bf2d4, -1.0f, 1.0f);
                        if (self->fAttachReverse)
                            lean = -lean;
                        self->uAttachLean = GSmoothA__FffffP4SMPAPf(self->uAttachLean, self->duAttachLean, lean * (2.0f - __builtin_fabsf(lean)), g_2dded0.dt,
                                                              &D_002BF320, &self->duAttachLean);
                        self->awAttachLean[0] = GMax(self->uAttachLean, 0.0f);
                        self->awAttachLean[6] = GMax(-self->uAttachLean, 0.0f);
                        self->awAttachLean[3] = 1.0f - self->awAttachLean[0] - self->awAttachLean[6];
                        ReblendAsegbl(self->pasegblAttachLean);
                    }
                    goto balance; /* retail does not test plo again on this path */
                }
                break;
            }
            }
        }
        break;
    }
    if (plo) {
    balance:
        VECTORQW vel;
        VECTORQW offset;
        VECTORQW velLocal;
        vel.q = VelocityXfAtPos((XF *)plo->Slot32(0), 0, pos.q);
        velLocal.q = RotateIntoMatrix(&self->matHeading, vel.q);
        float speed = LaneX(SqrtX(SquaredLengthXy(velLocal.q)));
        if (speed > 0.0001f) {
            float lean = GLimitLm(&g_2bbb60, GEvaluateClq(&g_2bf310, GMin(1.0f, speed / g_2bf300)));
            SetVector(&offset, velLocal.f[0] * g_2bf2d8 * lean / speed, velLocal.f[1] * g_2bf2d8 * lean / speed,
                      g_2bf2dc * Sqrt(1.0f - lean * lean));
        } else {
            offset.f[2] = 0.0f;
            offset.f[1] = 0.0f;
            offset.f[0] = 0.0f;
        }
        float zMin = GMin3(offset.f[2], GEvaluateClq(&g_2bf330, ((VECTOR *)&self->alookat[3]->offset)->z),
                           GEvaluateClq(&g_2bf330, ((VECTOR *)&self->alookat[4]->offset)->z));
        {
            VECTORQW offsetHead;
            offsetHead.q = VectorFromFloats3(offset.f[0], offset.f[1], zMin);
            SetActadjOffset(self->alookat[0], offsetHead.q);
        }
        QW offsetBody = VectorScaleX(offset.q, VectorHolderFromMemory(g_2bf2e0).m_q); // retail: lw rX,off(rX); qmtc2.ni rX
        if (self->jtcs == -1) {
            SetActadjOffset(self->alookat[2], offsetBody);
            SetActadjOffset(self->alookat[1], offsetBody);
        } else {
            SetActadjOffset(self->alookat[2], g_2a2dd0);
            SetActadjOffset(self->alookat[1], g_2a2dd0);
        }
    }
}
