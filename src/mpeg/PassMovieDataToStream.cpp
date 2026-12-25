// SPDX-License-Identifier: GPL-3.0-or-later
#include "cmpeg.h"
extern "C" int PassMovieDataToStream(sceMpeg *, sceMpegCbDataStr *chunk, CMpeg *mpeg) {
    return mpeg->audio.FAccept(chunk->size, chunk->data);
}
