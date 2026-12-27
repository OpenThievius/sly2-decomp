// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
#include "stepguard.h"
extern "C" {
int FIsBasicDerivedFrom(BASIC *pbasic, int cidBase);
int func_00208B38(STEPGUARD *self, int pbasic) {
    for (int index = 0; index < self->cclassFilter; index++) {
        if (FIsBasicDerivedFrom((BASIC *)pbasic, self->aclassFilter[index]) != 0) return 1;
    }
    return 0;
}
}
