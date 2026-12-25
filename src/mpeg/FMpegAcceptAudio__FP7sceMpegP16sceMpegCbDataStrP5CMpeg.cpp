// SPDX-License-Identifier: GPL-3.0-or-later
#include "cmpeg.h"
extern "C" int FMpegAcceptAudio__FP7sceMpegP16sceMpegCbDataStrP5CMpeg(sceMpeg *, sceMpegCbDataStr *chunk, CMpeg *mpeg) {
    return mpeg->audio.FAccept(chunk->size, chunk->data);
}
