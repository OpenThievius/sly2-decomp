// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
#include "stepguard.h"
extern "C" {
int FIsBasicDerivedFrom(BASIC *pbasic, int cidBase);
int func_002089F0(STEPGUARD *self, int pbasic) {
    for (int index = 0; index < self->cignoredClass; index++) {
        if (FIsBasicDerivedFrom((BASIC *)pbasic, self->aignoredClass[index]) != 0) return 1;
    }
    return 0;
}
}
