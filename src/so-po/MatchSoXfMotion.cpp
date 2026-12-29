// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
#include "so.h"
#include "xf.h"
#include "vu0inline.h"

extern "C" void SetLoPosMatFromXf(SO *, XF *);
/* the rate of change of a transform relative to pxfEnd (0: the world) */
extern "C" MATRIX4 *GetXfChainRateMatrix(MATRIX4 *pmatOut, XF *pxfFirst, XF *pxfEnd);

/* puts the object where the transform is and, when it has physics, gives it the transform's velocity and angular velocity */
extern "C" void MatchSoXfMotion(SO *pso, XF *pxf)
{
    SetLoPosMatFromXf(pso, pxf);
    if (pso->pphys != 0) {
        MATRIX4 matRate;
        {
            MATRIX4 converted;
            GetXfChainRateMatrix(&converted, pxf, 0);
            matRate = converted;
        }
        QW angularVelocity = VectorHolderFromFloats3(matRate.mat[1][2], matRate.mat[2][0], matRate.mat[0][1]).m_q;
        pso->Slot35(TransformPoint(pxf->matWorld.row[3], matRate.row[0], matRate.row[1], matRate.row[2], matRate.row[3]));
        pso->Slot36(angularVelocity);
    }
}
