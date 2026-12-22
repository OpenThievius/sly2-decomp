// SPDX-License-Identifier: GPL-3.0-or-later
#include "vu0inline.h"
#include "ps2inline.h"

int FIsZeroV__FP6VECTOR(QW v)
{
    return LaneXInGeneralRegister(SquaredLength(v)) < 4.0f;
}
