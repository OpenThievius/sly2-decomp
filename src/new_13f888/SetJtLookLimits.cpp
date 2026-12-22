// SPDX-License-Identifier: GPL-3.0-or-later
#include "jt.h"
void SetJtLookLimits(JT *pjt, LM *plmPan, LM *plmTilt, LM *plmRoll)
{
    pjt->lmPan = *plmPan;
    pjt->lmTilt = *plmTilt;
    pjt->lmRoll = *plmRoll;
}
