#include "clock.h"
#include "sly2.h"
#include "vu0inline.h"
#include "jt.h"
#include "crv.h"
#include "cm.h"
#include "matrix3q.h"
#include "pzo_hide.h"
#include "slotso.h"
struct SMOOTHED { char pad[0x10]; float g; };
struct CAMHOLD { char pad[0x114]; SMOOTHED *psm; };
struct ATTACH {
    JT *pso;
    int unk4;
    int state;
    char pad0C[0x14 - 0x0C];
    CRV *pcrv;
    char pad18[0x20 - 0x18];
    float s;
    char pad24[0x2C - 0x24];
    int dir;
    char pad30[0x40 - 0x30];
    VECTOR posTarget;
    float speed;
    char pad54[0x68 - 0x54];
    CAMHOLD *pcam;
};
union VU_SCALE { QW q; VECTOR v; };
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
    if (pattach->state != 0)
        return;
    pcpdefi->radHome = RadYawSo(pattach->pso);
    if (*(void **)((char *)pattach->pso + 0x1024) != pattach->pcam)
        return;
    pcpdefi->sAdjust = 0;
    int dir = pattach->dir;
    switch (dir) {
    case 1:
    case 2: {
            if (FIsBasicDerivedFrom(pattach->pcrv, 0xC)) {
                CRV *pcrv = pattach->pcrv;
                float s;
                if (pattach->dir == 1) {
                    s = pattach->s + (pattach->speed * 125.0f) * pattach->speed;
                    if (!pcrv->closed) {
                        float sMax = SMaxCrv(pcrv);
                        if (((ATTACHCRV *)pcrv)->field_0x1BC & 2)
                            sMax += 100.0f;
                        s = s < sMax ? s : sMax;
                    }
                } else {
                    s = pattach->s - (pattach->speed * 125.0f) * pattach->speed;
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
                if (pattach->dir == 1) {
                    QW posBase = PosLoWorld(pattach->pso);
                    VU_SCALE scale;
                    QW qscale = scale.q = VectorFromFloat((pattach->speed * 125.0f) * pattach->speed);
                    MATRIX3Q *pmat = PmatLoWorld(pattach->pso);
                    *(QW *)&pattach->posTarget = VectorAdd(posBase, VectorScaleX(pmat->row[1], qscale));
                } else {
                    QW posBase = PosLoWorld(pattach->pso);
                    VU_SCALE scale;
                    QW qscale = scale.q = VectorFromFloat((pattach->speed * 125.0f) * pattach->speed);
                    MATRIX3Q *pmat = PmatLoWorld(pattach->pso);
                    *(QW *)&pattach->posTarget = VectorSub(posBase, VectorScaleX(pmat->row[1], qscale));
                }
                pattach->posTarget.z += 50.0f;
            }
        break;
    }
    case 0:
        *(QW *)&pattach->posTarget = PosLoWorld(pattach->pso);
        pattach->posTarget.z += 50.0f;
        break;
    case 3:
    default:
        break;
    }
    if (FIsBasicDerivedFrom(pattach->pcrv, 0xC) && !pattach->pcrv->closed) {
        float sEdge = 30.0f;
        float sMax = SMaxCrv(pattach->pcrv) - sEdge;
        float sHalf = (sMax - sEdge) * 0.5f;
        float sRamp = sHalf < 300.0f ? sHalf : 300.0f;
        float sLo = sRamp + sEdge;
        float sHi = sMax - sRamp;
        float s = pattach->s;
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
        pattach->pcam->psm->g = GSmooth(pattach->pcam->psm->g, gTarget, g_2dded0.dt, &D_002BF348, 0);
    }
    switch (pattach->state) {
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
