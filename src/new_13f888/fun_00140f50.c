/* SPDX-License-Identifier: GPL-3.0-or-later */
#include "jtview.h"

int ZapTakeDamage(void *pvZap, struct ZPD *pzpd);

void func_00140F50(struct JTVIEW *pjt, struct ZPD *pzpd) {
    ZapTakeDamage(pjt->zap, pzpd);
}
