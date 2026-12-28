/* SPDX-License-Identifier: GPL-3.0-or-later */
#include "hbsk.h"

void SO_OnPoolClaim(struct HBSK *phbsk); /* extern */

void OnHbskPoolClaim(struct HBSK *phbsk) {
    SO_OnPoolClaim(phbsk);
    phbsk->hbsks = 0;
}
