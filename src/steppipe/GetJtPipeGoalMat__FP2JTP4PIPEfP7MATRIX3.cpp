// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
#include "types.h"
#include "vu.h"
#include "matrix3q.h"
#include "crv.h"
#include "pipe.h"
#include "ps2inline.h"
#include "vu0inline.h"
#include "util_splice_bif_api.h"
#include "splice_ref_crv_api.h"
float GModPositive(float value, float modulus);

extern "C" {
f32 SMinCrv(struct CRV *crv);
f32 SMaxCrv(struct CRV *crv);
void EvaluateCrvFromU(CRV *, float, QW *, QW *);

extern "C" void GetPathPosFromS(struct CRV *pcrv, QW *ppos, QW *pnormTangent, f32 s);
MATRIX3Q BuildRotateVectorsMatrix(QW, QW);
struct LO;
QW bevy_camera_follow_track_heading_weight(LO *from, LO *to, QW vector);
extern QW g_2a2da0;
extern QW g_2a2dc0;
}

/* the unit vector along v, or fallback when v is shorter than 0.0001 */
static inline QW NormalizeOr(QW v, QW fallback)
{
    QW length = SqrtX(DotProduct(v, v));
    if (LaneX(length) < 0.0001f)
        return fallback;
    return ScaleByReciprocalX(v, length);
}

/* makes *pvec a unit vector: its length before */
static inline float Normalize(VECTOR *pvec)
{
    VECTOR vec = *pvec;
    QW length = SqrtX(DotProduct(*(QW *)&vec, *(QW *)&vec));
    *(QW *)pvec = ScaleByReciprocalX(*(QW *)&vec, length);
    return LaneX(length);
}

/* the frame of a rider at s along a pipe: z along the pipe (against it unless fReverse), y toward the pipe's up vector turned with the pipe from
   its start. Where the pipe runs nearly against its start direction (cosine under -0.9), a place 20, 40, ... to either side along it is used to turn it. */
extern "C" void GetJtPipeGoalMat__FP2JTP4PIPEfP7MATRIX3(PIPE *ppipe, float s, int fReverse, MATRIX3Q *pmat)
{
    MATRIX3Q mat;
    VECTOR dirStart;
    VECTOR dirAtS;
    VECTOR dir;
    float sMin = SMinCrv(ppipe);
    float sMax = SMaxCrv(ppipe);
    EvaluateCrvFromU(ppipe, UMinCrv(ppipe), 0, (QW *)&dirStart);
    *(QW *)&dirStart = NormalizeOr(*(QW *)&dirStart, g_2a2da0);
    for (int iTry = 0;; iTry++) {
        float ds;
        if (iTry & 1)
            ds = 10.0f * (float)(iTry + 1);
        else
            ds = (float)iTry * -10.0f;
        float sTry = s + ds;
        if (ppipe->closed == 0) {
            if (sTry < sMin)
                continue;
            // Bug: tests s, not sTry, so a place past the far end is not skipped; the points sampled there are clamped to the end.
            if (sMax < s)
                continue;
        } else {
            sTry = sMin + GModPositive(sTry - sMin, sMax - sMin);
        }
        VECTOR posAhead;
        VECTOR posBehind;
        GetPathPosFromS(ppipe, (QW *)&posAhead, 0, SLimitCrv(ppipe, sTry + 50.0f));
        GetPathPosFromS(ppipe, (QW *)&posBehind, 0, SLimitCrv(ppipe, sTry - 50.0f));
        *(QW *)&dir = NormalizeOr(VectorSub(*(QW *)&posAhead, *(QW *)&posBehind), g_2a2dc0);
        if (iTry == 0)
            dirAtS = dir;
        if (LaneXMoved(DotProduct(*(QW *)&dirStart, *(QW *)&dir)) > -0.9f)
            break;
    }
    MATRIX3Q matTurn;
    matTurn = BuildRotateVectorsMatrix(*(QW *)&dirStart, *(QW *)&dir);
    QW upPipe = bevy_camera_follow_track_heading_weight(ppipe, 0, ppipe->field_0x1C0);
    VECTOR up;
    *(QW *)&up = TransformVector(upPipe, matTurn.row[0], matTurn.row[1], matTurn.row[2]);
    mat.row[2] = NormalizeOr(*(QW *)&dirAtS, g_2a2dc0);
    mat.row[1] = CrossProduct(mat.row[2], *(QW *)&up);
    if (Normalize((VECTOR *)&mat.row[1]) < 0.0001f)
        mat.row[1] = GetPerpendicularVector(mat.row[2]);
    mat.row[0] = CrossProduct(mat.row[1], mat.row[2]);
    if (fReverse == 0) {
        mat.row[1] = VectorScaleX(mat.row[1], VectorHolderFromFloat(-1.0f).m_q);
        mat.row[2] = VectorScaleX(mat.row[2], VectorHolderFromFloat(-1.0f).m_q);
    }
    if (pmat != 0)
        *pmat = mat;
}
