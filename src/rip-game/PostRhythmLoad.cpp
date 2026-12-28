// SPDX-License-Identifier: GPL-3.0-or-later
#include "types.h"
#include "pmfarg.h"
struct RHYTHM;

struct LO;
extern "C" void PostLoLoad(LO *plo);
extern "C" {
void QueueSwCallback(char *, RHYTHM *, PMFARG, int);
extern char B_003DD490[];
extern const PMFCONSTANT D_002A5010; /* a pointer to BindRhythmCrowd */

/* Once the level is loaded, has the rhythm game bind its crowd. */
void PostRhythmLoad(RHYTHM *rhythm) {
    PostLoLoad((LO *)rhythm);
    QueueSwCallback(B_003DD490, rhythm, PMF_ARG(D_002A5010, D_002A5010.value), 0);
}
}
