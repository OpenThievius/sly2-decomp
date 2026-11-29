// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
#include "xf.h"
#include "stepguard.h"
#include "matrix3q.h"
#include "vu0inline.h"
extern "C" QW ConvertXfPos(XF *, XF *, QW);
extern "C" void BuildRotateVectorsMatrix(MATRIX3Q *, QW, QW);
extern "C" QW DecomposeRotateMatrixEuler(MATRIX3Q *);
void func_0020ACC0(STEPGUARD *pguard)
{
    MATRIX3Q rotation;
    QW converted = ConvertXfPos((XF *)pguard->field_0xF10, pguard->paim->pxfParent->pxfParent, pguard->vecLook);
    QW offset = VectorSub(converted, pguard->paim->pxfParent->mat.row[3]);
    BuildRotateVectorsMatrix(&rotation, *(QW *)&pguard->paim->pactFirst, offset);
    char *pact = (char *)pguard->pact;
    *(QW *)(pact + 0x20) = DecomposeRotateMatrixEuler(&rotation);
}
