// SPDX-License-Identifier: GPL-3.0-or-later
#include "attach.h"
extern "C" {
s32 func_00194640(ATTACH *pattach, int unused) {
    switch (pattach->kind) {
    case 8:
        if (pattach->field_0x0C >= 9 && pattach->field_0x0C <= 10)
            return 1;
        break;
    case 12:
        return 1;
    }
    return 0;
}

}
