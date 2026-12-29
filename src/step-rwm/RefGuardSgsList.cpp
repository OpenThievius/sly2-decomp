// SPDX-License-Identifier: GPL-3.0-or-later
#include "stepguard.h"
#include "cref.h"
#include "goals.h"
extern "C" {
s32 AsgsFromGrfsgs(u64, s32 *);
CRef RefArgListFromArray(int count, int otyp, void *pv);

CRef RefGuardSgsList(STEPGUARD *pguard) {
    s32 asgs[0x30] __attribute__((aligned(16)));
    return RefArgListFromArray(AsgsFromGrfsgs(pguard->grfsgs, asgs), 0x1010, asgs);
}

}
