// SPDX-License-Identifier: GPL-3.0-or-later
#include "cplcy.h"
extern "C" {
void CPLCY_Destruct(CPTN *);
extern float D_002C41A8[2]; // a range
#define LARGEST_FLOAT 3.4028235e38f

// Resets the tunnel policy: an empty range is opened to every value, and no tunnel is followed.
void ResetFollowCameraController(CPTN *pcptn) {
    CPLCY_Destruct(pcptn);
    D_002C41A8[0] = -LARGEST_FLOAT;
    D_002C41A8[1] = LARGEST_FLOAT;
    pcptn->ptn = 0;
    pcptn->ptnfn = 0;
}
}
