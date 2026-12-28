// SPDX-License-Identifier: GPL-3.0-or-later
#include "subtitle.h"
#include "new_2271f8_api.h"

extern "C" {

void ResetSubtitle(SUBTITLE *psubtitle) {
    psubtitle->sid = -1;
    psubtitle->color = func_002275B8(-1);
    psubtitle->grf = 0;
}
}
