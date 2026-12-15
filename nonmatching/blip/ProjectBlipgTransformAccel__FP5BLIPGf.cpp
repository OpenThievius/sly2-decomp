#include "sly2.h"
#include "dl.h"
#include "vu0inline.h"
#include "ps2inline.h"
#include "blip.h"
#include "clock.h"
#include "vu.h"
extern int g_2c3c5c;
struct SPRBUF { void *first; int pad0; void *second; int pad1; void *third; char pad2[0x3C]; };
extern "C" SPRBUF B_003DD2CC[];
extern "C" MATRIX4 CalculateEmitdvMatrix(EMITDV *emitdv);
extern "C" void FlushCache(int);
extern "C" void LoadSprBuf__Fie(int, ...);
extern "C" void SaveSprBuf__FPve(void *, ...);
extern "C" void func_00201998(void);
extern "C" int func_002417F0(int, int, int);
extern int g_2de59c;
extern "C" void RemoveBlip__FP4BLIP(BLIP *);
extern "C" int CblipeProjectBlipTransformAccel__FP7MATRIX4G8VU_FLOATP5BLIPPP5BLIPVP5BLIPXi6BLIPOKP6VECTORT7(MATRIX4 *, VU_FLOAT, void *, void *, void *, int, int, VECTOR *, VECTOR *);
extern float g_2a4af4;
extern float g_2a4af8;

extern "C" void *ProjectBlipgTransformAccel__FP5BLIPGf(BLIPG *pblipg, float dt)
{
    VECTOR posMin;
    VECTOR posMax;
    *(QW *)&posMin = 0;
    posMin.x = posMin.y = posMin.z = g_2a4af4;
    *(QW *)&posMax = 0;
    posMax.x = posMax.y = posMax.z = g_2a4af8;
    MATRIX4 matDv;
    matDv = CalculateEmitdvMatrix(&pblipg->emitdv);
    DLI iterator;
    PushDli(&iterator, &pblipg->dlBlips);
    BLIP *pblip = (BLIP *)PvFirst(&iterator);
    int first = pblip->iblipfLatest;
    char *pblipf = (char *)pblip + first * 0x840;
    FlushCache(0);
    {
        int cb = pblip->cblipe << 4;
        LoadSprBuf__Fie(cb, pblipf, cb, pblipf + 0x2B0, cb, pblipf + 0x560, 0, 0);
    }
    while (pblip != 0) {
        func_00201998();
        BLIP *pblipNext = (BLIP *)PvStep(&iterator);
        if (pblipNext != 0) {
            int latest = pblipNext->iblipfLatest;
            char *pblipf = (char *)pblipNext + latest * 0x840;
            int cb = pblipNext->cblipe << 4;
            LoadSprBuf__Fie(cb, pblipf, cb, pblipf + 0x2B0, cb, pblipf + 0x560, 0, 0);
        }
        VU_FLOAT vecDt(g_2dded0.dt);
        int dead = CblipeProjectBlipTransformAccel__FP7MATRIX4G8VU_FLOATP5BLIPPP5BLIPVP5BLIPXi6BLIPOKP6VECTORT7(
            &matDv, vecDt, B_003DD2CC[g_2c3c5c].first, B_003DD2CC[g_2c3c5c].second, B_003DD2CC[g_2c3c5c].third,
            pblip->cblipe, pblipg->blipok, &posMin, &posMax);
        int next = (pblip->iblipfLatest + 1) & 1;
        char *pblipfOut = (char *)pblip + next * 0x840;
        SaveSprBuf__FPve(pblipfOut, pblipfOut + 0x2B0, pblipfOut + 0x560, 0);
        pblip->cblipe -= dead;
        pblipg->cblipe -= dead;
        if (pblip->cblipe < 1)
            RemoveBlip__FP4BLIP(pblip);
        else
            pblip->iblipfLatest = next;
        pblip = pblipNext;
    }
    func_002417F0(g_2de59c, 0, 0);
    if (pblipg->cblipe < 1) {
        pblipg->Remove();
    } else {
        QW half = VectorFromFloat(0.5f);
        QW maxima = *(QW *)&posMax;
        QW center = BlendX(half, *(QW *)&posMin, half, maxima);
        float radius = LaneX(SqrtX(SquaredLength(VectorSub(center, maxima))));
        float base = pblipg->radiusBase;
        pblipg->center = center;
        pblipg->radius = radius + base;
    }
    PopDli(&iterator);
    return g_2dd2fc;
}
