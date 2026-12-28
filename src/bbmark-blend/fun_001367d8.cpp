// SPDX-License-Identifier: GPL-3.0-or-later
#include "bentley.h"
#include "sly2.h"
extern "C" void SetBentleyState(BENTLEY *, int);
extern "C" void func_001367D8(BENTLEY *pbentley)
{
    int state;
    do {
        state = pbentley->field_0x1800;
        switch (state) {
        case 0:
            break;
        case 1:
            if (pbentley->psoSurface != 0) {
                SetBentleyState(pbentley, 0);
                pbentley->SetPlayable(1);
            }
            break;
        }
    } while (pbentley->field_0x1800 != state && pbentley->field_0x1800 != -1);
}
