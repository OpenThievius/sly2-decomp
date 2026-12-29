// SPDX-License-Identifier: GPL-3.0-or-later
#include "jt.h"
extern "C" void SetJtLookLimits(JT *pjt, LM *plmPan, LM *plmTilt, LM *plmRoll)
{
    pjt->lmPan = *plmPan;
    pjt->lmTilt = *plmTilt;
    pjt->lmRoll = *plmRoll;
}
