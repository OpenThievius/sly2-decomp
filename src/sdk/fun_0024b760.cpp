// SPDX-License-Identifier: GPL-3.0-or-later
#include "mpeg.h"
extern "C" {
s32 GetMpegFieldPicture(MPEGHANDLE *handle, int first, int second);
s32 GetMpegFramePicture(MPEGHANDLE *handle, int first, int second);
int func_0024B760(MPEGHANDLE *handle, int first, int second) {
    if (handle->state->pictureStructure != 3) {
        return GetMpegFramePicture(handle, first, second);
    } else {
        return GetMpegFieldPicture(handle, first, second);
    }
}
}
