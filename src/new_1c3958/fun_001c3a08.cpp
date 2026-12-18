// SPDX-License-Identifier: GPL-3.0-or-later
#include "vu0inline.h"
#include "sly2.h"
#include "matrix3q.h"

struct PIPE;
extern "C" {
void GetJtPipeGoalMat__FP2JTP4PIPEfP7MATRIX3(PIPE *ppipe, int fReverse, float s, MATRIX3Q *pmat);
void GetPathPosFromS(PIPE *ppipe, VECTOR *ppos, VECTOR *pnormTangent, float s);
extern float g_2c0d04;
}

void func_001C3A08(PIPE *ppipe, int unused, QW *pposOut, float s)
{
    MATRIX3Q mat;
    VECTOR pos;
    GetJtPipeGoalMat__FP2JTP4PIPEfP7MATRIX3(ppipe, 1, s, &mat);
    GetPathPosFromS(ppipe, &pos, 0, s);
    if (pposOut != 0) {
        VectorHolder scale = VectorHolderFromMemory(g_2c0d04); // retail: lw v0,0xD04(v0); qmtc2.ni v0
        *pposOut = ScaleAddX(*(QW *)&pos, mat.row[0], scale.m_q);
    }
}
