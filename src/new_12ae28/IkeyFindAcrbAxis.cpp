// SPDX-License-Identifier: GPL-3.0-or-later
#include "types.h"
#include "acr.h"

extern "C" {

s32 IkeyFindAcrbAxis(ACRAXIS *pacr, f32 time) {
    s32 last = pacr->ckey - 1;
    s32 index;
    for (index = 1; index < last; index++) {
        if (time < pacr->atime[index])
            break;
    }
    return index;
}

}
