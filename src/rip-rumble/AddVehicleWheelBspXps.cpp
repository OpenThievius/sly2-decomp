// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
#include "alloc.h"
#include "vehicle.h"
#include "geom.h"
#include "lsg.h"
#include "sw.h"
#include "ps2inline.h"
#include "vu0inline.h"
#include "vu0class.h"
#include "rows3.h"
#include "cstackframe.h"
#include "vectorquad.h"
#include "bsp.h"
#include "xp.h"

/* GEOMSURF::grf marks used while walking the faces near the wheel */
enum {
    grfsurfNearWheel = 0x400,
    grfsurfWalked = 0x800
};

/* where an edge between two faces, or a clipped probe, crosses the wheel's plane, in the wheel's space */
struct CROSS {
    VECTORQUAD pos;
    GEOMSURF *apsurf[2];
    s32 fUsed;
    s32 unknown_0x1C;
};

extern "C" {
struct LO;
QW ConvertAloPos(LO *from, LO *to, QW position);
QW *__as__6VECTORG9VU_VECTOR(QW *self, QW value);
MATRIX4 InvertMatrix4Affine(MATRIX4 *pmat);
void InitPlaneFromNormalPos(QW *plane, QW normal, QW pos);
void *memset(void *, int, unsigned int);
void *AllocateBackMemory(ALLOCREQ *);
s32 PruneBsp__FP3BSPP6VECTORfPP3BSP(BSP *pbsp, BSP *pbspMax, QW pos, float radius, s32 *pcbspLeft, BSP **ppbspNext);
int ClsgClipEdgeToBsp(BSP *, BSP *pbspMax, QW pos0, QW pos1, int clsgMax, LSG *alsg);
QW TransformPlane(MATRIX4 *, QW plane);
void PxpAdd(SW *psw, GEOM *pgeomA, GEOM *pgeomB, QW pos, QW normal, float gScale, int kind, int nUser, int arg8, XP **ppxpHead);
QW *func_002564C0(QW *);
extern SW g_sw;
extern QW g_2a2dc0;
extern QW D_002C2150[5];
}

/* whether a point is farther than sRadius from the wheel's centre */
static inline int FOutsideRadius(QW pos, float sRadius)
{
    return sRadius * sRadius < LaneXMoved(SquaredLength(pos));
}

/* vector operations on holders, by value, for the probe loop */
static inline VectorHolder ScaleVector(VectorHolder vector, VectorHolder scale)
{
    VectorHolder result;
    result.m_q = VectorScaleX(vector.m_q, scale.m_q);
    return result;
}
static inline VectorHolder BlendVectors(VectorHolder scaleFirst, VectorHolder first, VectorHolder scaleSecond, VectorHolder second)
{
    VectorHolder result;
    result.m_q = BlendX(scaleFirst.m_q, first.m_q, scaleSecond.m_q, second.m_q);
    return result;
}
static inline VectorHolder TransformPosition(const MATRIX4 *pmat, VectorHolder pos)
{
    VectorHolder result;
    result.m_q = TransformPoint(pos.m_q, pmat->row[0], pmat->row[1], pmat->row[2], pmat->row[3]);
    return result;
}
static inline VectorHolder VectorAt(const QW *pvector)
{
    VectorHolder result;
    result.m_q = *pvector;
    return result;
}

/* the wheel's matrix: rotation rows from *prot, translation pos */
static inline void LoadMatrixFromPosRot(MATRIX4 *pmat, QW pos, ROWS3 *prot)
{
    __as__6VECTORG9VU_VECTOR(&pmat->row[3], pos);
    *(ROWS3 *)pmat = *prot;
    pmat->mat[3][3] = 1.0f;
    pmat->mat[2][3] = 0.0f;
    pmat->mat[1][3] = 0.0f;
    pmat->mat[0][3] = 0.0f;
}

/* fills memory with one byte value */
static inline void FillMemory(void *pv, int value, int cb)
{
    memset(pv, value, cb);
}

static inline void *PvAllocStack(int cb)
{
    ALLOCREQ req;
    req.cb = cb;
    req.cbAlign = 0x10;
    return AllocateBackMemory(&req);
}

extern "C" void AddVehicleWheelBspXps(VEHICLE *pvehicle, VEHICLEWHEEL *pwheel, GEOM *pgeomOther, int cbsp, void *absp, BSP *pbspRoot, XP **ppxpFirst)
{
    int ccross = 0;
    int ibsp;
    GEOMSURF *psurf;
    CROSS *pcross;
    MATRIX4 matWheel;
    MATRIX4 *pmatWheel;
    MATRIX4 *pmatWorld = pvehicle->PmatWorld();
    pmatWheel = &matWheel;
    LoadMatrixFromPosRot(pmatWheel, ConvertAloPos(pvehicle, 0, pwheel->pos), (ROWS3 *)pmatWorld);
    MATRIX4 matInverse;
    matInverse = InvertMatrix4Affine(pmatWheel);
    float sTravel = pwheel->lmTravel.gMax - pwheel->lmTravel.gMin;
    float sRadius = pwheel->radius;
    QW planeWheel;
    {
        VECTORQUAD plane;
        InitPlaneFromNormalPos(&plane.q, matWheel.row[1], matWheel.row[3]);
        planeWheel = plane.q;
    }

    CROSS across[64];
    FillMemory(across, 0, sizeof(across));
    CStackFrame frame;
    const int cbspMax = 0x1555;
    LSG alsg[16];
    s32 cbspLeft;
    BSP *pbspNext;
    pbspNext = (BSP *)PvAllocStack(cbspMax * sizeof(BSP));
    BSP *abspFirst = pbspNext;
    cbspLeft = cbspMax;
    if (PruneBsp__FP3BSPP6VECTORfPP3BSP(pbspRoot, (BSP *)0x7FFFFFFF, matWheel.row[3], Sqrt(sRadius * sRadius + sTravel * sTravel), &cbspLeft, &pbspNext) != 2) {
        return;
    }
    int cbspPruned = pbspNext - abspFirst;
    GEOMSURF *asurf = pgeomOther->shapeWorld.asurf;
    pbspNext -= 1;

    for (ibsp = 0; ibsp < cbspPruned; ibsp++) {
        psurf = abspFirst[ibsp].psurf;
        psurf->grf |= grfsurfNearWheel;
    }

    for (ibsp = 0; ibsp < cbspPruned; ibsp++) {
        psurf = abspFirst[ibsp].psurf;
        if (psurf->grf & grfsurfWalked)
            continue;
        psurf->grf |= grfsurfWalked;
        for (GEOMEDGE *pedge = psurf->apedgeFirst[0]; pedge != 0; pedge = pedge->apedgeNext[0]) {
            GEOMSURF *psurfOther = &asurf[pedge->aisurf[0]];
            if (psurfOther == psurf)
                psurfOther = &asurf[pedge->aisurf[1]];
            if ((psurfOther->grf & grfsurfNearWheel) == 0)
                continue;
            QW *apos = pgeomOther->shapeWorld.apos;
            QW pos0 = apos[pedge->aipos[0]];
            QW pos1 = apos[pedge->aipos[1]];
            float sDist0 = LaneXMoved(PlaneDistance(planeWheel, pos0));
            float sDist1 = LaneXMoved(PlaneDistance(planeWheel, pos1));
            float u = sDist0 / (sDist0 - sDist1);
            if (u < 0.0f)
                continue;
            if (u > 1.0f)
                continue;
            VECTORQUAD posLerp;
            VECTORQUAD posLocal;
            posLerp.q = BlendX(VectorHolderFromFloat(1.0f - u).m_q, pos0, VectorHolderFromFloat(u).m_q, pos1);
            posLocal.q = TransformPoint(posLerp.q, matInverse.row[0], matInverse.row[1], matInverse.row[2], matInverse.row[3]);
            if (posLocal.v.z > 0.0f) {
                if (sRadius < __builtin_fabsf(posLocal.v.x))
                    continue;
            } else if (FOutsideRadius(posLocal.q, sRadius)) {
                continue;
            }
            pcross = &across[ccross];
            ccross++;
            QW planeCopy;
            func_002564C0(&planeCopy);
            QW planeEdge = planeWheel;
            float gSide = LaneXMoved(DotProduct(planeEdge, VectorSub(pos0, pos1)));
            planeCopy = planeEdge;
            if (gSide < 0.0f) {
                pcross->apsurf[1] = psurfOther;
                pcross->apsurf[0] = psurf;
            } else {
                pcross->apsurf[0] = psurfOther;
                pcross->apsurf[1] = psurf;
            }
            pcross->pos.q = posLocal.q;
        }
    }

    for (ibsp = 0; ibsp < cbspPruned; ibsp++) {
        psurf = abspFirst[ibsp].psurf;
        psurf->grf &= ~(grfsurfNearWheel | grfsurfWalked);
    }

    VectorHolder posPrev = TransformPosition(&matWheel, BlendVectors(VectorHolderMoveFloat(sRadius), VectorAt(&D_002C2150[0]), VectorHolderMoveFloat(sTravel), VectorAt(&g_2a2dc0)));
    for (unsigned int iprobe = 0; iprobe < 6; iprobe++) {
        VectorHolder posProbe;
        if (iprobe < 5) {
            posProbe = ScaleVector(VectorAt(&D_002C2150[iprobe]), VectorHolderMoveFloat(sRadius));
        } else {
            posProbe = BlendVectors(VectorHolderMoveFloat(sRadius), VectorAt(&D_002C2150[4]), VectorHolderMoveFloat(sTravel), VectorAt(&g_2a2dc0));
        }
        VectorHolder posNext = TransformPosition(&matWheel, posProbe);
        int clsg = ClsgClipEdgeToBsp(pbspNext, (BSP *)0x7FFFFFFF, posPrev.m_q, posNext.m_q, 16, alsg);
        for (int ilsg = 0; ilsg < clsg; ilsg++) {
            LSG *plsg = &alsg[ilsg];
            if (plsg->apsurf[0] != 0) {
                pcross = &across[ccross];
                ccross++;
                pcross->apsurf[1] = plsg->apsurf[0];
                pcross->pos.q = TransformPosition(&matInverse, VectorAt(&plsg->apos[0])).m_q;
            }
            if (plsg->apsurf[1] != 0) {
                pcross = &across[ccross];
                ccross++;
                pcross->apsurf[0] = plsg->apsurf[1];
                pcross->pos.q = TransformPosition(&matInverse, VectorAt(&plsg->apos[1])).m_q;
            }
        }
        posPrev = posNext;
    }

    float gLiftBest = 0.0f;
    VectorHolder posBest;
    for (int ipass = 0; ipass < 2; ipass++) {
        for (int icross = 0; icross < ccross; icross++) {
            pcross = &across[icross];
            float xLow;
            float xHigh;
            switch (ipass) {
            case 0: {
                if (pcross->apsurf[1] == 0)
                    continue;
                if (pcross->apsurf[0] == 0)
                    xLow = -3.40282347e+38f;
                else
                    xLow = pcross->pos.v.x;
                xHigh = 3.40282347e+38f;
                CROSS *pcrossEnd = 0;
                for (int icrossOther = 0; icrossOther < ccross; icrossOther++) {
                    if (across[icrossOther].apsurf[0] == pcross->apsurf[1]) {
                        float x = across[icrossOther].pos.v.x;
                        if (xLow < x && x < xHigh) {
                            xHigh = x;
                            pcrossEnd = &across[icrossOther];
                        }
                    }
                }
                if (pcrossEnd != 0)
                    pcrossEnd->fUsed = 1;
                break;
            }
            case 1:
                if (pcross->apsurf[0] == 0)
                    continue;
                if (pcross->fUsed != 0)
                    continue;
                xLow = -3.40282347e+38f;
                if (pcross->apsurf[1] == 0)
                    xHigh = 3.40282347e+38f;
                else
                    xHigh = pcross->pos.v.x;
                break;
            }
            VECTORQUAD planeLocal;
            planeLocal.q = TransformPlane(&matInverse, pcross->apsurf[1 - ipass]->normal);
            if (planeLocal.v.z < 0.0f)
                continue;
            float gSlope = -planeLocal.v.x / planeLocal.v.z;
            float x = Sqrt(sRadius * sRadius * gSlope * gSlope / (gSlope * gSlope + 1.0f));
            if (gSlope < 0.0f)
                x = -x;
            if (x < xLow)
                x = xLow;
            else if (xHigh < x)
                x = xHigh;
            float z = -Sqrt(sRadius * sRadius - x * x);
            VECTORQUAD posWheel;
            posWheel.v.x = x;
            posWheel.v.y = 0.0f;
            posWheel.v.z = z;
            float gLift = -LaneXMoved(PlaneDistance(planeLocal.q, posWheel.q)) / planeLocal.v.z;
            gLift = sTravel < gLift ? sTravel : gLift;
            if (gLiftBest < gLift) {
                gLiftBest = gLift;
                VECTORQUAD posTop;
                posTop.q = VectorFromFloats3(x, 0.0f, z + gLiftBest);
                posBest.m_q = posTop.q;
            }
        }
    }

    if (gLiftBest > 0.0f) {
        QW posContact = TransformPosition(&matWheel, posBest).m_q;
        QW normal;
        func_002564C0(&normal);
        normal = planeWheel;
        PxpAdd(&g_sw, pvehicle->ageom, pgeomOther, posContact, normal, gLiftBest, 10, 0, 0, ppxpFirst);
    }
}
