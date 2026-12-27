/* SPDX-License-Identifier: GPL-3.0-or-later */
/* Whether two values, or the x, y and z of two quadwords, lie within 0.0001 of each other. C++ only. */
#ifndef SLY2_NEARQW_H
#define SLY2_NEARQW_H
#include "sly2.h"
#include "ps2inline.h"

extern "C" int FFloatsNear__Ffff(float, float, float);

static inline int Near(float a, float b) { return FFloatsNear__Ffff(a, b, 0.0001f); }

static inline int Near3(QW p, QW q)
{
    return Near(LaneX(p), LaneX(q)) && Near(LaneYInGeneralRegister(p), LaneYInGeneralRegister(q)) &&
           Near(LaneZInGeneralRegister(p), LaneZInGeneralRegister(q));
}

#endif
