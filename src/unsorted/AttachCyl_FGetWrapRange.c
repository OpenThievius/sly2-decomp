/* SPDX-License-Identifier: GPL-3.0-or-later */
#include "types.h"
#include "lm.h"
#include "pzo_hide.h"

s32 AttachCyl_FGetWrapRange(struct ATTACHCYL *attach, struct LM *range) {
    range->gMin = attach->heightOffset * -3.1415927f;
    range->gMax = attach->heightOffset * 3.1415927f;
    return 1;
}
