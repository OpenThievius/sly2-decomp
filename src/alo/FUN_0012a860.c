/* SPDX-License-Identifier: GPL-3.0-or-later */
#include "alo.h"

struct XF;
struct ALO;

struct XF *PxfFromRef(unsigned ref, struct ALO *parent, struct ALO *alo);

void FUN_0012a860(struct ALO *palo, int id) {
    PxfFromRef(id, (struct ALO *)palo->psoParent, 0);
}
