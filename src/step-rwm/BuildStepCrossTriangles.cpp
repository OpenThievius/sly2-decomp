// SPDX-License-Identifier: GPL-3.0-or-later
#include "step.h"
#include "vu0inline.h"
extern "C" MATRIX4 *PmatLoWorld(LO *plo);
struct LO;
extern "C" s128 PosLoWorld(LO *plo);
extern "C" unsigned int D_002C3CC8[2][3];

void BuildStepCrossTriangles(STEP *step, QW (*out)[3])
{
    QW positions[5];
    QW base = *step->ppos;
    QW rowX = PmatLoWorld(step)->row[0];
    QW rowY = PmatLoWorld(step)->row[1];
    positions[0] = PosLoWorld(step);
    positions[1] = VectorAdd(base, VectorScaleX(rowX, VectorHolderFromFloat(step->field_0x220).m_q));
    positions[2] = VectorAdd(base, VectorScaleX(rowY, VectorHolderFromFloat(step->field_0x220).m_q));
    positions[3] = VectorAdd(base, VectorScaleX(rowX, VectorHolderFromFloat(-step->field_0x220).m_q));
    positions[4] = VectorAdd(base, VectorScaleX(rowY, VectorHolderFromFloat(-step->field_0x220).m_q));
    for (unsigned i = 0; i < 2; i++)
    {
        unsigned *index = D_002C3CC8[i];
        for (unsigned j = 0; j < 3; j++)
            out[i][j] = *(positions + index[j]);
    }
}
