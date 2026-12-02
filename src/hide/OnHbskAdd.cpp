/* SPDX-License-Identifier: GPL-3.0-or-later */
#include "sw.h"
#include "hbsk.h"
extern SW B_003DD490;
extern "C" {

void AppendDlEntry(struct DL *pdl, struct HBSK *phbsk); /* extern */
void func_001F3EA8(struct HBSK *phbsk);                 /* extern */

void OnHbskAdd(struct HBSK *phbsk) {
    func_001F3EA8(phbsk);
    AppendDlEntry(&B_003DD490.dlHbsk, phbsk);
}
}
