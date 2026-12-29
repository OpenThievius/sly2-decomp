/* SPDX-License-Identifier: GPL-3.0-or-later */
#include "types.h"
extern "C" {
char *ReadRomVersion(void);
extern char D_002C8378[0xE];
s32 IsT10K(void) {
    if (D_002C8378[0] == 0) {
        ReadRomVersion();
    }
    return D_002C8378[4] == 0x54;
}
}
