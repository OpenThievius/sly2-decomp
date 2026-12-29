// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
#include "ps2inline.h"
extern "C" float Vec4_GetX(const QW *pvec)
{
    return LaneX(*pvec);
}
