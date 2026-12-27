// SPDX-License-Identifier: GPL-3.0-or-later
#include "blot.h"

extern "C" {
void SetBlotLabelList(BLOT *blot, s32 count, s32 *labels) {
    for (s32 ilabel = 0; ilabel < count && (unsigned)ilabel < 10; ilabel++)
        blot->alabel[ilabel] = labels[ilabel];
    blot->Select(-1);
}
}
