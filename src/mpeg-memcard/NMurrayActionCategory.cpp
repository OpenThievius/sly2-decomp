// SPDX-License-Identifier: GPL-3.0-or-later
#include "murray.h"
extern "C" {
struct JT;
s32 func_00143C78(JT *self);

s32 NMurrayActionCategory(MURRAY *pmurray) {
    if (pmurray->field_0x204 != 0) {
        return 0;
    }
    if ((pmurray->field_0x13D8 == 1) || (pmurray->state == MURRAYS_Pipe)) {
        return 0;
    }
    return func_00143C78(pmurray);
}

}
