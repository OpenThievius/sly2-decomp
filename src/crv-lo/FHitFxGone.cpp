/* SPDX-License-Identifier: GPL-3.0-or-later */
#include "sw.h"
#include "dl.h"
extern SW g_sw;
extern "C" {

int FFindDlEntry(DL *pdl, void *pv);

s32 FHitFxGone(void *pfx)
{
    return FFindDlEntry(&g_sw.dlHitfx, pfx) == 0;
}
}
