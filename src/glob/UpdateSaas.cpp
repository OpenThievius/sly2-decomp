// SPDX-License-Identifier: GPL-3.0-or-later
#include "dl.h"
#include "sw.h"
#include "sly2.h"
#include "saa.h"
extern SW B_003DD490;
extern "C" {
s32 FUpdatableSaa__FP3SAA(struct SAA *saa);
void UpdateSaas(void)
{
    CListWalk walk(&B_003DD490.slSaa);
    for (SAA *saa = (SAA *)B_003DD490.slSaa.pvFirst; saa && saa->owner == 0; saa = saa->next) {
        if (FUpdatableSaa__FP3SAA(saa) != 0)
            saa->Update();
    }
}
}
