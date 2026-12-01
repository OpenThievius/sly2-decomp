// SPDX-License-Identifier: GPL-3.0-or-later
#include "asega.h"
#include "pmfarg.h"
#include "sw.h"

struct UL { u64 v; } __attribute__((packed));
extern "C" {
void PostLoLoad();
void QueueSwCallback(SW *, ASEG *, PMFARG, int);
extern SW B_003DD490;
extern const UL D_002A46C8;
void PostAsegLoad(ASEG *paseg)
{
    PostLoLoad();
    int count = paseg->field_0xB0;
    if (count != 0) {
        QueueSwCallback(&B_003DD490, paseg, PMF_ARG(D_002A46C8, D_002A46C8.v), count);
    }
}
}
