// SPDX-License-Identifier: GPL-3.0-or-later
#include "guardview.h"
struct LO;

QW ConvertAloPos(struct LO *from, struct LO *to, QW position);
void TranslateSoToPos();                            /* extern */

void TranslateStepToPos(struct STEPVIEW *pstep) {
    TranslateSoToPos();
    pstep->posWorld = ConvertAloPos(pstep, 0, pstep->posLocal);
}
