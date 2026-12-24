// SPDX-License-Identifier: GPL-3.0-or-later
#include "mpeg.h"
extern "C" {
s32 func_0024B148(MPEGHANDLE *handle, int first, int second);
s32 func_0024B2B8(MPEGHANDLE *handle, int first, int second);
int func_0024B760(MPEGHANDLE *handle, int first, int second) {
    if (handle->state->pictureStructure != 3) {
        return func_0024B2B8(handle, first, second);
    } else {
        return func_0024B148(handle, first, second);
    }
}
}
