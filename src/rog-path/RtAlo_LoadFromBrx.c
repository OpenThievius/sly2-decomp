/* SPDX-License-Identifier: GPL-3.0-or-later */
#include "types.h"
struct XFM;

void LoadXfmFromBrx(struct XFM *pxfm, void *pbis);

void RtAlo_LoadFromBrx(void *prtalo, void *pbis) {
    LoadXfmFromBrx(prtalo, pbis);
}
