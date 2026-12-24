/* SPDX-License-Identifier: GPL-3.0-or-later */
#include "ps2inline.h"

/* lane y of the vector at `vector` */
extern "C" float Vec4_GetY(const QW *vector)
{
    return LaneYInGeneralRegister(*vector);
}
