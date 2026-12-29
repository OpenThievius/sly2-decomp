// SPDX-License-Identifier: GPL-3.0-or-later
#include "pipe.h"

extern "C" {
void CloneCrv(CRV *, CRV *);

void ClonePipe(PIPE *pipe, PIPE *pipeSrc) {
    BYTES8 saved = pipe->kept;
    CloneCrv(pipe, pipeSrc);
    pipe->kept = saved;
}
}
