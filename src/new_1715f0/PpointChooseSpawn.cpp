// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
#include "cm.h"
#include "lm.h"
#include "clock.h"
#include "ps2inline.h"
#include "vu0inline.h"
#include "matrix3q.h"
#include "guardspawner.h"
#include "crv.h"
#include "stackframe.h"

struct GEOM;

extern "C" {
extern const float D_002A53E0;
extern float D_002BE5E4; /* no spawn nearer to the player than this */
extern float D_002BE5E8; /* the spacing of the samples along a path */
extern LM g_2bbb60;
extern QW g_2a2dc0;
void GetHitTestList(int *, GEOM ***);
struct LO;
s128 PosLoWorld(LO *plo);
MATRIX4 *PmatLoWorld(LO *plo);
f32 SMaxCrv(struct CRV *crv);
float GRandInRange(float, float);
LM *PgFindCrvExcludedRange(CRVEX *pranges, float s);
void GetPathPosFromS(struct CRV *pcrv, QW *ppos, QW *pnormTangent, f32 s);
float atan2f(float, float);
MATRIX3Q LoadRotateMatrixRad(float, QW);
int NCheckSpawnPosition(GUARDSPAWNER *, QW, int, int, float);
}

/* an offset turned by an orientation and added to a position */
// steer-ok: retail recomputes the offset address per use; written out at both sites it scores 30
static inline QW PosFromOffset(QW pos, const MATRIX3Q *pmat, QW offset)
{
    return VectorAdd(pos, TransformVector(offset, pmat->row[0], pmat->row[1], pmat->row[2]));
}

extern "C" GUARDSPAWNPOINT *PpointChooseSpawn(GUARDSPAWNER *pspawner, QW posFocus, QW *ppos, MATRIX3Q *pmat, int *pfFlip)
{
    float sRadiusMin = D_002A53E0;
    for (int ilo = 0; ilo < pspawner->clo; ilo++) {
        float sRadius = pspawner->aplo[ilo]->radius;
        sRadiusMin = sRadiusMin < sRadius ? sRadiusMin : sRadius;
    }
    CSTACKFRAME frame;
    VECTOR posBest;
    MATRIX3Q matBest;
    int cgeom;
    GEOM **apgeom;
    GUARDSPAWNPOINT *ppointBest;
    int fFlipBest = 0;
    QW posPoint;
    CStackFrame_Construct(&frame);
    GetHitTestList(&cgeom, &apgeom);
    ppointBest = 0;
    float sBest = D_002A53E0;
    for (int ipoint = 0; ipoint < pspawner->count; ipoint++) {
        GUARDSPAWNPOINT *ppoint = &pspawner->points[ipoint];
        if (ppoint->fBusy)
            continue;
        if (g_2dded0.t < ppoint->tReady)
            continue;
        LO *plo = ppoint->plo;
        if (!plo)
            continue;
        if (((plo->grfo >> 60) & 1) == 0)
            continue;
        switch (ppoint->kind) {
        case 0:
        case 2: {
            MATRIX3Q mat;
            float sRadius;
            switch (ppoint->kind) {
            case 0:
                posPoint = PosLoWorld(ppoint->plo);
                mat = *(MATRIX3Q *)PmatLoWorld(ppoint->plo);
                sRadius = ppoint->plo->radius;
                break;
            case 2:
                sRadius = sRadiusMin;
                posPoint = PosLoWorld(ppoint->plo);
                mat = *(MATRIX3Q *)PmatLoWorld(ppoint->plo);
                break;
            }
            float s = LaneX(SqrtX(SquaredLengthXy(VectorSub(posFocus, posPoint))));
            if (s < D_002BE5E4)
                continue;
            if (sBest < s)
                continue;
            for (int ioffset = 0; ioffset < pspawner->offsetCount; ioffset++) {
                QW posTest = PosFromOffset(posPoint, &mat, pspawner->offsets[ioffset]);
                if (!NCheckSpawnPosition(pspawner, posTest, cgeom, (int)apgeom, sRadius))
                    goto LNextPoint;
            }
            sBest = s;
            matBest = mat;
            ppointBest = ppoint;
            *(QW *)&posBest = posPoint;
            break;
        }
        case 1: {
            int csample = (int)(SMaxCrv((CRV *)plo) / D_002BE5E8);
            for (int isample = 0; isample < csample; isample++) {
                float sPath = D_002BE5E8 * ((float)isample + GRandInRange(g_2bbb60.gMin, g_2bbb60.gMax));
                if (PgFindCrvExcludedRange(((CRVRANGES *)plo)->ranges, sPath))
                    continue;
                VECTOR pos;
                VECTOR normal;
                GetPathPosFromS((CRV *)plo, (QW *)&pos, (QW *)&normal, sPath);
                float s = LaneX(SqrtX(SquaredLengthXy(VectorSubByReference(posFocus, *(QW *)&pos))));
                if (s < D_002BE5E4)
                    continue;
                if (sBest < s)
                    continue;
                int fFlip = LaneX(DotProduct(g_cm.mat.row[0], *(QW *)&normal)) < 0.0f;
                if (!fFlip)
                    *(QW *)&normal = VectorScaleX(*(QW *)&normal, VectorHolderFromFloat(-1.0f).m_q);
                int ioffset = 0;
                MATRIX3Q mat = LoadRotateMatrixRad(atan2f(normal.y, normal.x), g_2a2dc0);
                for (; ioffset < pspawner->offsetCount; ioffset++) {
                    QW posTest = PosFromOffset(*(QW *)&pos, &mat, pspawner->offsets[ioffset]);
                    if (!NCheckSpawnPosition(pspawner, posTest, cgeom, (int)apgeom, sRadiusMin))
                        break;
                }
                if (ioffset < pspawner->offsetCount)
                    continue;
                sBest = s;
                posBest = pos;
                matBest = mat;
                fFlipBest = fFlip;
                ppointBest = ppoint;
            }
            break;
        }
        }
    LNextPoint:;
    }
    *(VECTOR *)ppos = posBest;
    *pmat = matBest;
    *pfFlip = fFlipBest;
    CStackFrame_Destructor(&frame, 2);
    return ppointBest;
}
