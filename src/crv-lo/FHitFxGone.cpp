/* SPDX-License-Identifier: GPL-3.0-or-later */
#include "sw.h"
#include "dl.h"
extern SW B_003DD490;
extern "C" {

s32 FFindDlEntry(struct DL *pdl, void *pv);

s32 FHitFxGone(void *pfx)
{
    return FFindDlEntry(&B_003DD490.dlHitfx, pfx) == 0;
}
}
