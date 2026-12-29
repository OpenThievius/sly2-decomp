// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
#include "jt.h"
extern "C" void SetJtLookTarget(JT *pjt, int kind, LO *plo);
extern "C" void SetJtLookTargetHeld(JT *self, int kind, LO *plo)
{
    SetJtLookTarget(self, kind, plo);
    self->fLookHold = 1;
}
