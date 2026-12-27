// SPDX-License-Identifier: GPL-3.0-or-later
#include "gadgetobj.h"
#include "jt.h"

extern "C" {
int FIgnoreSoIntersection(SO *pso, SO *psoOther);
struct BASIC;
int FIsBasicDerivedFrom(BASIC *pbasic, int cidBase);
int IMax(int, int);

int FIgnoreGadgetObjIntersection(GADGETOBJ *pgadget, SO *psoOther) {
    int fIgnore = FIgnoreSoIntersection(pgadget, psoOther);
    int state = pgadget->state;
    if ((state == 0) || (state == 4)) {
        if (FIsBasicDerivedFrom(psoOther, CID_JT) != 0) {
            fIgnore = IMax(fIgnore, 1);
        }
    }
    return fIgnore;
}
}
