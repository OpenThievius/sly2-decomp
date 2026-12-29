// SPDX-License-Identifier: GPL-3.0-or-later
#include "types.h"
#include "pmfarg.h"
struct RHYTHM;

struct LO;
extern "C" void PostLoLoad(LO *plo);
extern "C" {
void QueueSwCallback(char *, RHYTHM *, PMFARG, int);
extern char g_sw[];
extern const PMFCONSTANT g_pmfBindRhythmCrowd; /* a pointer to BindRhythmCrowd */

/* Once the level is loaded, has the rhythm game bind its crowd. */
void PostRhythmLoad(RHYTHM *rhythm) {
    PostLoLoad((LO *)rhythm);
    QueueSwCallback(g_sw, rhythm, PMF_ARG(g_pmfBindRhythmCrowd, g_pmfBindRhythmCrowd.value), 0);
}
}
