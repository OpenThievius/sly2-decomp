// SPDX-License-Identifier: GPL-3.0-or-later
#include "types.h"

extern "C" {
extern char *B_003E1C4C; /* the level table's entries, 8 bytes each (LoadLevelTableFromBrx) */

void *func_002109B8(int index) {
    return B_003E1C4C + index * 8;
}
}
