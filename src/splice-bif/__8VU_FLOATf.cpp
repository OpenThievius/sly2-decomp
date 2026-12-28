// SPDX-License-Identifier: GPL-3.0-or-later
// source:sly1-decomp StoreFloatAsQuadword (src/main/script_machine.cpp, AGPL-3.0, same maintainers)
#include "types.h"
#include "ps2inline.h"
#include "vu.h"

// A float in lane x of a quadword.
VU_FLOAT::VU_FLOAT(float value)
{
    u128 quadword = (u128)QuadFromFloat(value);
    const s128& slot = (s128)quadword;
    m_q = *(const QW*)&slot;
}
