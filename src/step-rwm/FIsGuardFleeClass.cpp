// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
#include "stepguard.h"
extern "C" {
int FIsBasicDerivedFrom(BASIC *pbasic, int cidBase);
int FIsGuardFleeClass(STEPGUARD *self, BASIC *pbasic) {
    for (int index = 0; index < self->cclassFilter; index++) {
        if (FIsBasicDerivedFrom(pbasic, self->aclassFilter[index]) != 0) return 1;
    }
    return 0;
}
}
