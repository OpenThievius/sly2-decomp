// SPDX-License-Identifier: GPL-3.0-or-later
#include "vu0inline.h"
#include "sly2.h"
#include "matrix3q.h"

struct PIPE;
extern "C" {
void GetJtPipeGoalMat__FP2JTP4PIPEfP7MATRIX3(PIPE *ppipe, float s, int fReverse, MATRIX3Q *pmat);
void GetPathPosFromS(PIPE *ppipe, VECTOR *ppos, VECTOR *pnormTangent, float s);
extern float g_2c0d04;
}

extern "C" void GetPipeFrontPos(PIPE *ppipe, int unused, QW *pposOut, float s)
{
    MATRIX3Q mat;
    VECTOR pos;
    GetJtPipeGoalMat__FP2JTP4PIPEfP7MATRIX3(ppipe, s, 1, &mat);
    GetPathPosFromS(ppipe, &pos, 0, s);
    if (pposOut != 0) {
        VectorHolder scale = VectorHolderFromMemory(g_2c0d04);
        *pposOut = ScaleAddX(*(QW *)&pos, mat.row[0], scale.m_q);
    }
}
