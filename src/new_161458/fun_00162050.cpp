// SPDX-License-Identifier: GPL-3.0-or-later
#include "cref.h"
#include "new_161458_api.h"

struct LIST;

extern "C" {
CRef *RefSetArgArrayFromList(CRef *prefResult, LIST *plist, int otyp, int unused, int *pcState, int *astate);

int func_00162050(LIST *plist) {
    int astate[8];
    int cstate;
    CRef ref;
    RefSetArgArrayFromList(&ref, plist, 0x1050, 6, &cstate, astate);
    return GrfOfStates(cstate, astate);
}

}
