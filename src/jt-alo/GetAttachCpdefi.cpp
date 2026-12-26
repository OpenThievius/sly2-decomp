#include "clock.h"
#include "sly2.h"
#include "vu0inline.h"
#include "jt.h"
#include "crv.h"
#include "cm.h"
#include "matrix3q.h"
#include "pzo_hide.h"
#include "smp.h"
#include "vectorquad.h"
#include "attach.h"
#include "tn.h"
/* the first curve of a camera step (TNFN, tnfn.h, whose CLQ clashes with the one clq.h gives jt.h) */
struct TNFNOFFSET { u8 unknown_0x0[0x10]; /* 0x10 */ f32 g0; };
extern SMP D_002BF348;
extern "C" float RadYawSo(JT *);
extern "C" int FIsBasicDerivedFrom(void *, int);
extern "C" float SMaxCrv(CRV *);
extern "C" float SMinCrv(CRV *);
extern "C" void GetPathPosFromS(CRV *, float, QW *, int);
extern "C" QW PosLoWorld(JT *);
extern "C" MATRIX3Q *PmatLoWorld(JT *);
float GSmooth(float, float, float, SMP *, float *);

static inline float GClamp(float g, float gMin, float gMax)
{
    if (g < gMin)
        return gMin;
    if (gMax < g)
        return gMax;
    return g;
}

void GetAttachCpdefi(ATTACH *pattach, CPDEFI *pcpdefi)
{
    if (pattach->kind != 0)
        return;
    pcpdefi->radHome = RadYawSo(pattach->pjt);
    if (pattach->pjt->ptn != pattach->ptn)
        return;
    pcpdefi->sAdjust = 0;
    int dir = pattach->field_0x2C;
    switch (dir) {
    case 1:
    case 2: {
            if (FIsBasicDerivedFrom(pattach->ptarget, 0xC)) {
                CRV *pcrv = (CRV *)pattach->ptarget;
                float s;
                if (pattach->field_0x2C == 1) {
                    s = pattach->value + (pattach->speed * 125.0f) * pattach->speed;
                    if (!pcrv->closed) {
                        float sMax = SMaxCrv(pcrv);
                        if (((ATTACHCRV *)pcrv)->field_0x1BC & 2)
                            sMax += 100.0f;
                        s = s < sMax ? s : sMax;
                    }
                } else {
                    s = pattach->value - (pattach->speed * 125.0f) * pattach->speed;
                    if (!pcrv->closed) {
                        float sMin = SMinCrv(pcrv);
                        if (((ATTACHCRV *)pcrv)->field_0x1BC & 1)
                            sMin -= 100.0f;
                        s = s > sMin ? s : sMin;
                    }
                }
                GetPathPosFromS(pcrv, s, (QW *)&pattach->posTarget, 0);
                pattach->posTarget.z += 125.0f;
            } else {
                if (pattach->field_0x2C == 1) {
                    QW posBase = PosLoWorld(pattach->pjt);
                    VECTORQUAD scale;
                    QW qscale = scale.q = VectorFromFloat((pattach->speed * 125.0f) * pattach->speed);
                    MATRIX3Q *pmat = PmatLoWorld(pattach->pjt);
                    *(QW *)&pattach->posTarget = VectorAdd(posBase, VectorScaleX(pmat->row[1], qscale));
                } else {
                    QW posBase = PosLoWorld(pattach->pjt);
                    VECTORQUAD scale;
                    QW qscale = scale.q = VectorFromFloat((pattach->speed * 125.0f) * pattach->speed);
                    MATRIX3Q *pmat = PmatLoWorld(pattach->pjt);
                    *(QW *)&pattach->posTarget = VectorSub(posBase, VectorScaleX(pmat->row[1], qscale));
                }
                pattach->posTarget.z += 50.0f;
            }
        break;
    }
    case 0:
        *(QW *)&pattach->posTarget = PosLoWorld(pattach->pjt);
        pattach->posTarget.z += 50.0f;
        break;
    case 3:
    default:
        break;
    }
    if (FIsBasicDerivedFrom(pattach->ptarget, 0xC) && !((CRV *)pattach->ptarget)->closed) {
        float sEdge = 30.0f;
        float sMax = SMaxCrv((CRV *)pattach->ptarget) - sEdge;
        float sHalf = (sMax - sEdge) * 0.5f;
        float sRamp = sHalf < 300.0f ? sHalf : 300.0f;
        float sLo = sRamp + sEdge;
        float sHi = sMax - sRamp;
        float s = pattach->value;
        float gTarget;
        float t;
        if (s < sLo) {
            t = GClamp((sLo - s) / sRamp, 0.0f, 1.0f);
            gTarget = -t * t * 150.0f;
        } else if (sHi < s) {
            t = GClamp((s - sHi) / sRamp, 0.0f, 1.0f);
            gTarget = t * t * 150.0f;
        } else {
            gTarget = 0.0f;
        }
        ((TNFNOFFSET *)pattach->ptn->pstep)->g0 = GSmooth(((TNFNOFFSET *)pattach->ptn->pstep)->g0, gTarget, g_2dded0.dt, &D_002BF348, 0);
    }
    switch (pattach->kind) {
    case 0:
    case 13:
        pcpdefi->cfk = 1;
        break;
    case 1:
    case 3:
    case 4:
        break;
    default:
        pcpdefi->grfcpd |= 1;
        break;
    }
}
