/* SPDX-License-Identifier: GPL-3.0-or-later */
#include "mpeg.h"
extern "C" {
void sceIpuStopDMA(IPUSTATE *state);
s32 func_0024B9A0(MPEGHANDLE *handle) {
    sceIpuStopDMA(&handle->state->ipuState);
    return 1;
}
}
