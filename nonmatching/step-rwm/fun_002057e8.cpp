// SPDX-License-Identifier: GPL-3.0-or-later
#include "step.h"
#include "vu0inline.h"
extern "C" QW *PmatLoWorld(void *);
extern "C" QW PosLoWorld(void *);
extern "C" unsigned int D_002C3CC8[2][3];

void func_002057E8(STEP *step, QW (*out)[3])
{
    QW positions[5];
    QW base = *step->ppos;
    QW rowX = PmatLoWorld(step)[0];
    QW rowY = PmatLoWorld(step)[1];
    positions[0] = PosLoWorld(step);
    VectorHolder scale = VectorHolderFromFloat(step->field_0x220);
    positions[1] = VectorAdd(base, VectorScaleX(rowX, scale.m_q));
    positions[2] = VectorAdd(base, VectorScaleX(rowY, scale.m_q));
    scale = VectorHolderFromFloat(-step->field_0x220);
    positions[3] = VectorAdd(base, VectorScaleX(rowX, scale.m_q));
    positions[4] = VectorAdd(base, VectorScaleX(rowY, scale.m_q));
    for (unsigned i = 0; i < 2; i++)
        for (unsigned j = 0; j < 3; j++)
            out[i][j] = positions[D_002C3CC8[i][j]];
}
