// SPDX-License-Identifier: GPL-3.0-or-later
#include "stepguard.h"
#include "cref.h"
#include "goals.h"
extern "C" {
s32 AsgsFromGrfsgs(u64, s32 *);
CRef func_00200F58(int count, int otyp, void *pv);

CRef func_00209A88(STEPGUARD *pguard) {
    s32 asgs[0x30] __attribute__((aligned(16)));
    return func_00200F58(AsgsFromGrfsgs(pguard->grfsgs, asgs), 0x1010, asgs);
}

}
