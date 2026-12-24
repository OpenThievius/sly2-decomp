/* SPDX-License-Identifier: GPL-3.0-or-later */
#include "ps2inline.h"

/* lane z of the vector at `vector` */
extern "C" float Vec4_GetZ(const QW *vector)
{
    return LaneZInGeneralRegister(*vector);
}
