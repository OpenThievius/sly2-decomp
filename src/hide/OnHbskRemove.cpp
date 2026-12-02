/* SPDX-License-Identifier: GPL-3.0-or-later */
#include "sw.h"
#include "hbsk.h"
extern SW B_003DD490;
extern "C" {

void RemoveDlEntry(struct DL *pdl, struct HBSK *phbsk); /* extern */
void func_001F3E00(struct HBSK *phbsk);                 /* extern */

void OnHbskRemove(struct HBSK *phbsk) {
    func_001F3E00(phbsk);
    RemoveDlEntry(&B_003DD490.dlHbsk, phbsk);
}
}
