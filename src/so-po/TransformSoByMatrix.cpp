// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
#include "so.h"
#include "xf.h"
#include "sw.h"
extern SW g_sw;
extern "C" {
MATRIX4 __ml__FRC7MATRIX4T0(const MATRIX4 &, const MATRIX4 &);
void RefreshAloIkLimbLengths(SO *);
}

/* transforms the object's first XF by `matrix` and updates what hangs from it */
extern "C" void TransformSoByMatrix(SO *pso, const MATRIX4 &matrix)
{
    XF *pxf = pso->axf;
    pxf->mat = __ml__FRC7MATRIX4T0(matrix, pxf->mat);
    int generation = ++g_sw.generation;
    pso->axf->generation = generation;
    pso->UpdateXfWorldHierarchy();
    RefreshAloIkLimbLengths(pso);
}
