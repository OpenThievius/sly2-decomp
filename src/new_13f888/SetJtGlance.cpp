/* SPDX-License-Identifier: GPL-3.0-or-later */
#include "jt.h"

void SetJtGlance(JT *pjt, int fGlance) {
    pjt->fGlance = fGlance;
    pjt->tGlance = T_GLANCE_NONE;
}
