/* SPDX-License-Identifier: GPL-3.0-or-later */
#include "types.h"

struct LO *PloNew(int cid, struct SO *paloParent, int oid, int isplice);
extern struct LO *B_003DD48C;

void EnsureGuardSharedLo(void) {
    if (B_003DD48C == 0) {
        B_003DD48C = PloNew(0x7D, 0, 0x656, -1);
    }
}
