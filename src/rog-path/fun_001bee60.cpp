// SPDX-License-Identifier: GPL-3.0-or-later
#include "rtalo.h"
extern "C" {
void func_00169198(GLOBSET *pglobset, RTALO *prtalo);

void func_001BEE60(RTALO *prtalo) {
    if (prtalo->pwindow != 0) {
        for (s32 ipso = 0; ipso < prtalo->count; ipso++) {
            func_00169198(&prtalo->apso[ipso]->globset, prtalo);
        }
    }
}

}
