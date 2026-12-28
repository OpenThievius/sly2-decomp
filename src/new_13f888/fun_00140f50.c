/* SPDX-License-Identifier: GPL-3.0-or-later */
#include "jtview.h"

struct JTZAP;
struct ZPD;
int ZapTakeDamage(struct JTZAP *pzap, struct ZPD *pzpd);

void func_00140F50(struct JTVIEW *pjt, struct ZPD *pzpd) {
    ZapTakeDamage((struct JTZAP *)pjt->zap, pzpd);
}
