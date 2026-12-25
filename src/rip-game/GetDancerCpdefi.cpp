// SPDX-License-Identifier: GPL-3.0-or-later
#include "dancer.h"

// 135 degrees
#define DANCER_HOME_TURN 2.3561945f

// the camera's focus record (src/so/GetSoCpdefi__FP2SOfP6CPDEFI.cpp names radHome); only the angle is read here
struct CPDEFI {
    u8 unknown_0x0[0x30];
    f32 radHome;
};

void GetSoCpdefi__FP2SOfP6CPDEFI(DANCER *, CPDEFI *);

/* The camera focus of a dancer: an object's, its home angle turned by 135 degrees. */
void GetDancerCpdefi(DANCER *dancer, CPDEFI *focus) {
    GetSoCpdefi__FP2SOfP6CPDEFI(dancer, focus);
    focus->radHome = focus->radHome - DANCER_HOME_TURN;
}
