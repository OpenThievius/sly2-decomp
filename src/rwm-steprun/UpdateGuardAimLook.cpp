// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
#include "xf.h"
#include "stepguard.h"
#include "act.h"
#include "matrix3q.h"
#include "vu0inline.h"
extern "C" QW ConvertXfPos(XF *, XF *, QW);
extern "C" MATRIX3Q BuildRotateVectorsMatrix(QW, QW);
extern "C" QW DecomposeRotateMatrixEuler(MATRIX3 *pmat);
extern "C" void UpdateGuardAimLook(STEPGUARD *pguard)
{
    QW posLook = ConvertXfPos(pguard->field_0xF10, pguard->paim->pxfParent->pxfParent, pguard->vecLook);
    QW dpos = VectorSub(posLook, pguard->paim->pxfParent->mat.row[3]);
    MATRIX3Q mat = BuildRotateVectorsMatrix(*(QW *)&pguard->paim->pactFirst, dpos);
    ACTVAL *pact = (ACTVAL *)pguard->pact;
    pact->posGoal = DecomposeRotateMatrixEuler((MATRIX3 *)&mat);
}
