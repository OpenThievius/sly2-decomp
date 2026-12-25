// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
#include "alloc.h"
#include "crv.h"
#include "geom.h"
#include "grfentry.h"
#include "laser.h"
#include "lm.h"
#include "sw.h"
#include "ps2inline.h"
#include "vu0inline.h"

extern "C" {
void RemoveSoGeomsFromOxa(SO *);
void AddSoGeomsToOxa(SO *);
LO *PloFindSwObject_thunk(SW *, int, int, LO *);
int FIsBasicDerivedFrom(void *, int);
float SMaxCrv(CRV *);
void GetPathPosFromS(CRV *, QW *, QW *, float);
QW PosLoWorld(void *);
QW ConvertXfPos(XF *, XF *, QW);
void *AllocateZeroedFrontMemory(ALLOCREQ *);
void CloneGeom(GEOMSHAPE *, MATRIX4 *, GEOMSHAPE *);
void *memset(void *, int, unsigned);
extern SW B_003DD490;
extern float D_002C3610;
extern QW RO_002A2DF0;
extern QW RO_002A2E00;
}

static inline ALLOCREQ *Aligned(ALLOCREQ *preq)
{
    preq->cbAlign = 0x10;
    return preq;
}

static inline float GLimit(float g, float gMin, float gMax)
{
    if (g < gMin)
        return gMin;
    if (gMax < g)
        return gMax;
    return g;
}

/* the key of a run along the whole path at a constant speed, from `ppath->u` on */
static inline void SetRunKey(KEY *pkey, int fReverse, float sMax, SEGPATH *ppath)
{
    if (fReverse) {
        pkey->a = sMax;
        pkey->b = -ppath->speed;
        pkey->t = (1.0f - ppath->u) * ppath->period;
    } else {
        pkey->b = ppath->speed;
        pkey->t = ppath->u * ppath->period;
    }
}

extern "C" void BuildLaserBeams(LASER *plaser)
{
    RemoveSoGeomsFromOxa(plaser);
    QW posMin = RO_002A2DF0;
    QW posMax = RO_002A2E00;
    for (int ibeam = 0; ibeam < plaser->cbeam; ibeam++) {
        BEAM *pbeam = &plaser->abeam[ibeam];
        for (unsigned iseg = 0; iseg < 2; iseg++) {
            SEG *pseg = &pbeam->aseg[iseg];
            pseg->nState = -1;
            if (pseg->oid != -1) {
                LO *plo = PloFindSwObject_thunk(&B_003DD490, 1, pseg->oid, plaser);
                if (plo != 0) {
                    if (FIsBasicDerivedFrom(plo, 0xA)) {
                        CRV *pcrv = (CRV *)plo;
                        SEGPATH path = pseg->path;
                        int fReverse = 0;
                        path.u = GLimit(path.u, 0.0f, 1.0f);
                        if (path.speed < 0.0f) {
                            path.speed = -path.speed;
                            fReverse = 1;
                        }
                        path.period = __builtin_fabsf(path.period);
                        if (path.kind != 8 && path.kind != 0x10 && path.kind != 0)
                            path.kind = 8;
                        float sMax = SMaxCrv(pcrv);
                        if (0.0f < path.period)
                            path.speed = sMax / path.period;
                        else if (0.0f < path.speed)
                            path.period = sMax / path.speed;
                        float s = path.u * sMax;
                        if (path.speed == 0.0f || path.period == 0.0f) {
                            pseg->nState = 0;
                            GetPathPosFromS(pcrv, &pseg->pos, 0, s);
                        } else {
                            pseg->pcrv = pcrv;
                            KEY *akey = pseg->akey;
                            pseg->nState = 1;
                            pseg->s = s;
                            memset(akey, 0, sizeof(pseg->akey));
                            KEY *pkey;
                            switch (path.kind) {
                            case 8:
                                pseg->ckey = 1;
                                pkey = pseg->akey;
                                SetRunKey(pkey, fReverse, sMax, &path);
                                akey->sDuration = path.period;
                                pseg->ikey = 0;
                                break;
                            case 0:
                                pseg->ckey = 2;
                                pkey = pseg->akey;
                                SetRunKey(pkey, fReverse, sMax, &path);
                                akey->sDuration = path.period;
                                pkey = &pseg->akey[1];
                                if (fReverse)
                                    pkey->a = 0.0f;
                                else
                                    pkey->a = sMax;
                                pkey->b = 0.0f;
                                pkey->t = 0.0f;
                                pseg->ikey = 0;
                                break;
                            case 0x10: {
                                LM lmCruise; /* where the cruise starts and ends */
                                if (D_002C3610 * 3.0f <= sMax)
                                    lmCruise.gMin = D_002C3610;
                                else
                                    lmCruise.gMin = sMax * 0.2f;
                                lmCruise.gMax = sMax - lmCruise.gMin;
                                float sRamps = lmCruise.gMin + lmCruise.gMin;
                                float dtRamp = sRamps * path.period / (sMax + sRamps);
                                float dtCruise = path.period - (dtRamp + dtRamp);
                                path.speed = (sMax - sRamps) / dtCruise;
                                float accel = path.speed * path.speed / sRamps;
                                pseg->ckey = 6;
                                pkey = pseg->akey;
                                pkey->c = accel;
                                pkey->sDuration = dtRamp;
                                pkey = &pseg->akey[1];
                                pkey->a = lmCruise.gMin;
                                pkey->b = path.speed;
                                pkey->sDuration = dtCruise;
                                pkey = &pseg->akey[2];
                                pkey->a = lmCruise.gMax;
                                pkey->b = path.speed;
                                pkey->c = -accel;
                                pkey->sDuration = dtRamp;
                                pkey = &pseg->akey[3];
                                pkey->a = sMax;
                                pkey->c = -accel;
                                pkey->sDuration = dtRamp;
                                pkey = &pseg->akey[4];
                                pkey->a = lmCruise.gMax;
                                pkey->b = -path.speed;
                                pkey->sDuration = dtCruise;
                                pkey = &pseg->akey[5];
                                pkey->a = lmCruise.gMin;
                                pkey->b = -path.speed;
                                pkey->c = accel;
                                pkey->sDuration = dtRamp;
                                for (pseg->ikey = 0; pseg->ikey < 3; pseg->ikey++) {
                                    pkey = &pseg->akey[pseg->ikey];
                                    KEY *pkeyNext = pkey + 1;
                                    if (s < pkeyNext->a) {
                                        float t = (s - pkey->a) * 2.0f / (pkey->b + pkeyNext->b);
                                        if (fReverse) {
                                            pseg->ikey = 5 - pseg->ikey;
                                            pkey = &pseg->akey[pseg->ikey];
                                            pkey->t = pkey->sDuration - t;
                                        } else {
                                            pkey->t = t;
                                        }
                                        break;
                                    }
                                }
                                break;
                            }
                            }
                            u32 grfSw = plaser->grfSw;
                            if ((grfSw ^ 1) & 1)
                                plaser->pgrfentry->grf |= 2;
                            else
                                plaser->grfSw = grfSw | 2;
                        }
                    } else if (FIsBasicDerivedFrom(plo, 3) || FIsBasicDerivedFrom(plo, 0x30)) {
                        pseg->nState = 0;
                        pseg->pos = PosLoWorld(plo);
                    }
                }
            }
            if (pseg->nState == -1) {
                pseg->nState = 0;
                pseg->pos = PosLoWorld(plaser);
            }
            switch (pseg->nState) {
            case 0: {
                QW pos = pseg->pos;
                posMin = VectorMiniXyz(posMin, pos);
                posMax = VectorMaxXyz(posMax, pos);
                pseg->pos = ConvertXfPos(0, plaser->pxfRoot, pos);
                break;
            }
            case 1: {
                MATRIX4 mat = *pseg->pcrv->PmatWorld();
                CRV *pcrv;
                for (int icv = 0; pcrv = pseg->pcrv, icv < pcrv->ccv; icv++) {
                    QW pos = TransformPoint(pcrv->apos[icv], mat.row[0], mat.row[1], mat.row[2], mat.row[3]);
                    posMin = VectorMiniXyz(posMin, pos);
                    posMax = VectorMaxXyz(posMax, pos);
                }
                break;
            }
            }
        }
    }
    if (plaser->cbeam != 0) {
        ALLOCREQ req;
        plaser->cgeom = 1;
        req.cb = sizeof(GEOM);
        GEOM *pgeom = (GEOM *)AllocateZeroedFrontMemory(Aligned(&req));
        plaser->ageom = pgeom;
        pgeom->pxf = plaser->pxfRoot;
        pgeom->pso = plaser;
        pgeom->alo = plaser->oid;
        pgeom->grf |= 0x8000L << 33;
        pgeom->shapeLocal.cpos = 2;
        req.cb = 2 * sizeof(QW);
        pgeom->shapeLocal.apos = (QW *)AllocateZeroedFrontMemory(Aligned(&req));
        CloneGeom(&pgeom->shapeLocal, 0, &pgeom->shapeWorld);
        pgeom->shapeWorld.apos[0] = posMin;
        pgeom->shapeWorld.apos[1] = posMax;
        QW *pposLocal = &pgeom->shapeLocal.apos[0];
        *pposLocal = ConvertXfPos(0, plaser->pxfRoot, posMin);
        pposLocal = &pgeom->shapeLocal.apos[1];
        *pposLocal = ConvertXfPos(0, plaser->pxfRoot, posMax);
    }
    if ((int)(plaser->grfo >> 60) & 1)
        AddSoGeomsToOxa(plaser);
}
