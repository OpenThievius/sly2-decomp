// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
#include "ps2inline.h"
#include "vectorquad.h"

extern "C" void ComputeSinCos(float rad, float *pgSin, float *pgCos);

/* Euler angle rates to an angular velocity: the angles' y and z lanes give the frame, the rates' x, y, z are turned into it */
QW ConvertDeulToW__FP6VECTORN20(QW deul, QW rate)
{
    float sinY, cosY, sinZ, cosZ;
    ComputeSinCos(LaneYInGeneralRegister(deul), &sinY, &cosY);
    ComputeSinCos(LaneZInGeneralRegister(deul), &sinZ, &cosZ);
    float dy = LaneYInGeneralRegister(rate);
    float dx = LaneX(rate);
    float dz = LaneZInGeneralRegister(rate);
    float wx = cosY * cosZ * dx - sinZ * dy;
    float wy = cosY * sinZ * dx + cosZ * dy;
    float wz = -sinY * dx + dz;
    VECTORQUAD w;
    w.q = VectorFromFloats3(wx, wy, wz);
    return w.q;
}
