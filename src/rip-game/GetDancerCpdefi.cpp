// SPDX-License-Identifier: GPL-3.0-or-later
#include "dancer.h"
#include "cm.h"

// 135 degrees
#define DANCER_HOME_TURN 2.3561945f

void GetSoCpdefi__FP2SOfP6CPDEFI(DANCER *, CPDEFI *);

/* The camera focus of a dancer: an object's, its home angle turned by 135 degrees. */
extern "C" void GetDancerCpdefi(DANCER *dancer, CPDEFI *focus) {
    GetSoCpdefi__FP2SOfP6CPDEFI(dancer, focus);
    focus->radHome -= DANCER_HOME_TURN;
}
