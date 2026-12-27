// SPDX-License-Identifier: GPL-3.0-or-later
#include "types.h"
#include "ps2inline.h"
#include "jt.h"
#include "sdk_api.h"
extern "C" {
struct LO;
s128 PosLoWorld(LO *plo);
struct LO;
QW ConvertAloPos(LO *from, LO *to, QW position);
float atan2f(float, float);
extern float D_FLT_002BD2C0;
extern float D_FLT_002BD2C4;
}
extern "C" int func_001430C8(JT *pjt)
{
    int quadrant;
    if (pjt->ploLook) {
        QW pos = ConvertAloPos(0, pjt, PosLoWorld(pjt->ploLook));
        float angle = atan2f(LaneX(RotateWords3(pos)), LaneX(pos));
        float magnitude = fabsf(angle);
        if (magnitude < D_FLT_002BD2C0)
            quadrant = 0;
        else if (D_FLT_002BD2C4 < magnitude)
            quadrant = 3;
        else if (angle > 0.0f)
            quadrant = 1;
        else
            quadrant = 2;
    }
    int mask = 8;
    switch (pjt->kindLook) {
    case -1:
    case 0: break;
    case 1: mask = 0x10 << quadrant; break;
    case 2: mask = 0x100 << quadrant; break;
    case 3: mask = 0x1000; break;
    case 4: mask = 0x100; break;
    }
    return mask;
}
