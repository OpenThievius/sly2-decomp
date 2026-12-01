#include "sly2.h"
#include "ps2inline.h"
#include "vu0inline.h"
#include "matrix3q.h"
struct CLQ { float g0, g1, g2, pad; };
struct LM { float gMin, gMax; };
struct TN {
    char pad0[0x10C];
    void *pcrv;
    char pad1[0x120 - 0x110];
    int fCylinder;
    char pad2[0x12C - 0x124];
    int fFakeCylinder;
    char pad3[0x150 - 0x130];
    QW posFake;
    float sRadFake;
};
struct Frame {
    QW dposCam;
    QW vecTangent;
    QW posBase;
    MATRIX3Q junk;
    QW dposWorld;
};
extern "C" {
QW SetVectorCylind__FP6VECTORfff(float, float, float);
void GetPathPosFromS(float, void *, void *, void *);
MATRIX3Q BuildOrthonormalMatrixY__FP6VECTORT0P7MATRIX3(QW, QW);
QW ConvertAloPos(void *, void *, QW);
float fmodf(float, float);
extern QW g_2a2dc0;
}
void CalculateTnPos__FP2TNP6VECTORffP3CLQP2LM4FTNDT1(TN *ptn, float *pdposCrv, float sBase, float dsOffset, CLQ *aclq, LM *alm, int ftnd, QW *pposOther)
{
    Frame f;
    for (int icam = 0; icam < 3; icam++) {
        float gIn = pdposCrv[icam];
        float gMin = alm[icam].gMin;
        float gOut = aclq[icam].g0 + gIn * (aclq[icam].g1 + gIn * aclq[icam].g2);
        float gMax = alm[icam].gMax;
        if (gOut < gMin)
            gOut = gMin;
        else if (gMax < gOut)
            gOut = gMax;
        ((float *)&f.dposCam)[icam] = gOut;
    }
    if (ftnd == 2)
        ((float *)&f.dposCam)[0] = -((float *)&f.dposCam)[0];
    if (ptn->fCylinder != 0)
        f.dposCam = SetVectorCylind__FP6VECTORfff(((float *)&f.dposCam)[0], ((float *)&f.dposCam)[1], ((float *)&f.dposCam)[2]);
    QW up;
    QW tangent;
    if (ptn->pcrv != 0) {
        float sCam = (ftnd != 1) ? sBase - dsOffset : sBase + dsOffset;
        GetPathPosFromS(sCam, ptn->pcrv, &f.posBase, &f.vecTangent);
        tangent = f.vecTangent;
        up = g_2a2dc0;
    } else if (ptn->fFakeCylinder != 0) {
        float limit = ptn->sRadFake * 6.2831855f;
        float sCam;
        if (ftnd != 1)
            sCam = sBase - dsOffset;
        else
            sCam = sBase + dsOffset;
        sCam = fmodf(sCam, limit);
        QW radial = SetVectorCylind__FP6VECTORfff(sCam / ptn->sRadFake, ptn->sRadFake, 0.0f);
        up = g_2a2dc0;
        f.posBase = radial;
        f.posBase = VectorAdd(radial, ptn->posFake);
        QW cross = CrossProduct(up, radial);
        QW length = SqrtX(SquaredLength(cross));
        tangent = ScaleByReciprocalX(cross, length);
        f.vecTangent = tangent;
    } else {
        goto third;
    }
    {
        MATRIX3Q matFrame = BuildOrthonormalMatrixY__FP6VECTORT0P7MATRIX3(tangent, up);
        f.junk = matFrame;
        f.dposWorld = TransformVector(f.dposCam, matFrame.row[0], matFrame.row[1], matFrame.row[2]);
    }
    goto done;
third:
    ((float *)&f.dposCam)[0] = ((float *)&f.dposCam)[0] + dsOffset;
    ((float *)&f.posBase)[2] = 0.0f;
    ((float *)&f.posBase)[1] = 0.0f;
    ((float *)&f.posBase)[0] = 0.0f;
    f.dposWorld = ConvertAloPos(ptn, 0, f.dposCam);
done:
    *pposOther = VectorAdd(f.posBase, f.dposWorld);
}
