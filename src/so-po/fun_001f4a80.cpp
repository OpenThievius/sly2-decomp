// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
#include "so.h"
#include "xf.h"
#include "vu0inline.h"

extern "C" void SetLoPosMatFromXf(SO *, XF *);
/* the rate of change of a transform relative to pxfEnd (0: the world); the matrix comes back through the hidden pointer (fun_0022d148.cpp) */
extern "C" MATRIX4 func_0022D148(XF *, XF *);

/* puts the object where the transform is and, when it has physics, gives it the transform's velocity and angular velocity */
extern "C" void func_001F4A80(SO *pso, XF *pxf)
{
    SetLoPosMatFromXf(pso, pxf);
    if (pso->pphys != 0) {
        MATRIX4 matRate;
        matRate = func_0022D148(pxf, 0);
        QW w = VectorHolderFromFloats3(matRate.mat[1][2], matRate.mat[2][0], matRate.mat[0][1]).m_q;
        pso->Slot35(TransformPoint(pxf->matWorld.row[3], matRate.row[0], matRate.row[1], matRate.row[2], matRate.row[3]));
        pso->Slot36(w);
    }
}
