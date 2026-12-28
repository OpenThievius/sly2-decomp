// SPDX-License-Identifier: GPL-3.0-or-later
#include "types.h"
extern "C" {
/* the 16-byte result slot RefSetArgArrayFromList fills */
struct REFSLOT {
    u8 unknown_0x0[0x10];
};
void CRef_Destruct(REFSLOT *);
s32 GrfsgsFromAsgs(s32, s32 *);
REFSLOT *RefSetArgArrayFromList(REFSLOT *, void *, s32, s32, s32 *, s32 *);
s32 GrfsgsFromRef(void *refList) {
    s32 asgs[0x10] __attribute__((aligned(16)));
    REFSLOT ref __attribute__((aligned(16)));
    s32 casgs;
    RefSetArgArrayFromList(&ref, refList, 0x1010, 0x10, &casgs, asgs);
    s32 grfsgs = GrfsgsFromAsgs(casgs, asgs);
    CRef_Destruct(&ref);
    return grfsgs;
}
}
