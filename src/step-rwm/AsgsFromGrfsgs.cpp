// SPDX-License-Identifier: GPL-3.0-or-later
#include "types.h"
extern "C" {
u64 GrfsgsFromSgs(s32);

s32 AsgsFromGrfsgs(u64 grfsgs, s32 *asgs) {
    s32 csgs = 0;
    for (s32 sgs = 0x2E; sgs >= 0; sgs--) {
        if (grfsgs & GrfsgsFromSgs(sgs))
            asgs[csgs++] = sgs;
    }
    return csgs;
}

}
