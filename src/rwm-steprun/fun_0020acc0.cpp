// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
#include "xf.h"
#include "stepguard.h"
#include "matrix3q.h"
#include "vu0inline.h"
extern "C" QW ConvertXfPos(XF *, XF *, QW);
extern "C" MATRIX3Q BuildRotateVectorsMatrix(QW, QW);
extern "C" QW DecomposeRotateMatrixEuler(MATRIX3Q *);
void func_0020ACC0(STEPGUARD *pguard)
{
    QW converted = ConvertXfPos(pguard->field_0xF10, pguard->paim->pxfParent->pxfParent, pguard->vecLook);
    QW offset = VectorSub(converted, pguard->paim->pxfParent->mat.row[3]);
    MATRIX3Q rotation = BuildRotateVectorsMatrix(*(QW *)&pguard->paim->pactFirst, offset);
    char *pact = (char *)pguard->pact;
    *(QW *)(pact + 0x20) = DecomposeRotateMatrixEuler(&rotation);
}
