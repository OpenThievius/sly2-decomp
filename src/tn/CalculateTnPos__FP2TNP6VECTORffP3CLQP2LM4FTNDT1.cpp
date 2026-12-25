// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
#include "ps2inline.h"
#include "vu0inline.h"
#include "matrix3q.h"
#include "tn.h"
#include "crv.h"
#include "lm.h"

/* the 16-byte form its caller GetTnfnNose passes (include/clq.h has the 12-byte one) */
struct CLQ { float g0, g1, g2, g3; };
#define TWO_PI 6.2831855f
enum FTND { FTND_X, FTND_FORWARD, FTND_MIRROR };

/* the camera's place in the tunnel: its offset in the tunnel's frame, the point of the curve and the tangent there, the frame, the
   offset in the world */
struct TNFRAME
{
    VECTOR dposCam;
    VECTOR vecTangent;
    VECTOR posBase;
    MATRIX3Q mat;
    QW dposWorld;
};

extern "C" {
QW SetVectorCylind__FP6VECTORfff(float rad, float sXY, float sZ);
void GetPathPosFromS(CRV *, float, VECTOR *, VECTOR *);
MATRIX3Q BuildOrthonormalMatrixY__FP6VECTORT0P7MATRIX3(QW vecY, QW vecZ);
QW ConvertAloPos(void *, void *, QW);
float fmodf(float, float);
extern QW g_2a2dc0;
}

// The world position of the camera in the tunnel: its offset, each axis through its curve and limits, put in the tunnel's frame at
// dsOffset along from sBase (or before it, looking back).
void CalculateTnPos(TN *ptn, VECTOR *pdposCrv, float sBase, float dsOffset, CLQ *aclq, LM *alm, FTND ftnd, VECTOR *position)
{
    TNFRAME frame;
    for (int axis = 0; axis < 3; axis++, aclq++) {
        float gMin = alm[axis].gMin;
        float gMax = alm[axis].gMax;
        float gIn = (&pdposCrv->x)[axis];
        float gOut = aclq->g0 + gIn * (aclq->g1 + gIn * aclq->g2);
        if (gOut < gMin)
            gOut = gMin;
        else if (gMax < gOut)
            gOut = gMax;
        (&frame.dposCam.x)[axis] = gOut;
    }
    if (ftnd == FTND_MIRROR)
        frame.dposCam.x = -frame.dposCam.x;
    if (ptn->field_0x120 != 0)
        *(QW *)&frame.dposCam = SetVectorCylind__FP6VECTORfff(frame.dposCam.x, frame.dposCam.y, frame.dposCam.z);
    if (ptn->pcrv != 0) {
        float sCam = (ftnd != FTND_FORWARD) ? sBase - dsOffset : sBase + dsOffset;
        GetPathPosFromS(ptn->pcrv, sCam, &frame.posBase, &frame.vecTangent);
        frame.mat = BuildOrthonormalMatrixY__FP6VECTORT0P7MATRIX3(*(QW *)&frame.vecTangent, g_2a2dc0);
        frame.dposWorld = TransformVector(*(QW *)&frame.dposCam, frame.mat.row[0], frame.mat.row[1], frame.mat.row[2]);
    } else if (ptn->fFakeCylinder != 0) {
        float sAround = ptn->sRadFake * TWO_PI;
        float sCam;
        if (ftnd != FTND_FORWARD)
            sCam = sBase - dsOffset;
        else
            sCam = sBase + dsOffset;
        sCam = fmodf(sCam, sAround);
        QW radial = SetVectorCylind__FP6VECTORfff(sCam / ptn->sRadFake, ptn->sRadFake, 0.0f);
        QW up = g_2a2dc0;
        *(QW *)&frame.posBase = radial;
        *(QW *)&frame.posBase = VectorAdd(radial, ptn->posFake);
        QW cross = CrossProduct(up, radial);
        QW length = SqrtX(DotProduct(cross, cross));
        *(QW *)&frame.vecTangent = ScaleByReciprocalX(cross, length);
        frame.mat = BuildOrthonormalMatrixY__FP6VECTORT0P7MATRIX3(*(QW *)&frame.vecTangent, up);
        frame.dposWorld = TransformVector(*(QW *)&frame.dposCam, frame.mat.row[0], frame.mat.row[1], frame.mat.row[2]);
    } else {
        frame.dposCam.x = frame.dposCam.x + dsOffset;
        frame.posBase.z = 0.0f;
        frame.posBase.y = 0.0f;
        frame.posBase.x = 0.0f;
        frame.dposWorld = ConvertAloPos(ptn, 0, *(QW *)&frame.dposCam);
    }
    *(QW *)position = VectorAdd(*(QW *)&frame.posBase, frame.dposWorld);
}
