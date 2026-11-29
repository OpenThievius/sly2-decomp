// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
#include "jt.h"
#include "vu0inline.h"
extern "C" {
void SetJmpState(void *, int, int, int);
void func_00205008(JT *, int, void *, QW);
void func_00140C30(JT *pjt, int event, LO *ppath, QW pos)
{
    if (((ppath->grfo >> 60) & 1) == 0) {
        SetJmpState(pjt->PvJmp(), 0, 0, 0);
        return;
    }
    func_00205008(pjt, event, ppath, VectorSub(pos, pjt->posOffset));
}
}
