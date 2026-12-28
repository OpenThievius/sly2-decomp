// SPDX-License-Identifier: GPL-3.0-or-later
#include "types.h"
#include "ee.h"
#include "mpeg.h"
extern "C" int DecodeMpegPictureLoop(MPEGHANDLE *handle);
extern "C" int sceMpegGetPicture(MPEGHANDLE *handle, unsigned destination, unsigned size) {
    MPEGDEC *state = handle->state;
    state->usePictureDecode = 1;
    state->imageBuffer = EE_PHYSICAL(destination) | 0x20000000;
    state->strideStep = size;
    state->strideSelect = 0;
    state->field_0xF0 = 0;
    return DecodeMpegPictureLoop(handle);
}
