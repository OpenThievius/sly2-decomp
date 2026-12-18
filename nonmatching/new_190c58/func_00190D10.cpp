// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly.h"
#include "sw.h"
#include "xf.h"
#include "vu0inline.h"
extern "C" QW PosJtHangGrip(JT *);
extern "C" QW PosLoWorld(void *);
extern "C" QW ConvertXfVec(int, XF *, QW);
extern "C" MATRIX4 __ml__FRC7MATRIX4T0(const MATRIX4 &, const MATRIX4 &);
extern "C" void SolveIkLimb(void *, void *);
extern "C" SW B_003DD490;
extern "C" QW *__as__6VECTORG9VU_VECTOR(QW *, QW);
extern "C" void func_00190D10(SLY *sly)
{
    QW grip = VectorAdd(PosJtHangGrip(sly), sly->posHangOffset);
    QW origin = PosLoWorld(sly->apartHide[1]);
    QW local = ConvertXfVec(0, sly->field_0x19C4->pxfParent, VectorSub(grip, origin));
    XF *xf = sly->field_0x19C4;
    __as__6VECTORG9VU_VECTOR(&xf->mat.row[3], VectorAdd(xf->mat.row[3], local));
    xf->mat.mat[3][3] = 1.0f;
    ++B_003DD490.generation;
    sly->field_0x19C4->generation = B_003DD490.generation;
    xf->matWorld = __ml__FRC7MATRIX4T0(xf->pxfParent->matWorld, xf->mat);
    SolveIkLimb(sly, sly->field_0x19CC->pxfSource);
    sly->UpdateXfWorldHierarchy();
}
