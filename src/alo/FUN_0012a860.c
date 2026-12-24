/* SPDX-License-Identifier: GPL-3.0-or-later */
#include "alo.h"

struct XF *PxfFromRef(int, struct SO *, void *);

void FUN_0012a860(struct ALO *palo, int id) {
    PxfFromRef(id, palo->psoParent, 0);
}
