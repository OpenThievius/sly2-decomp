// SPDX-License-Identifier: GPL-3.0-or-later
/* The decoder's video stream callback: takes the chunk into the video ring, or gives 0 while there is no room for it. */
#include "cmpeg.h"
extern "C" s32 AcceptMovieDataIntoRing(sceMpeg *, sceMpegCbDataStr *chunk, CMpeg *mpeg) {
    u32 size = chunk->size;
    if (mpeg->qVideo.cbFree < size) {
        return 0;
    }
    mpeg->qVideo.CbFill(size, chunk->data);
    return 1;
}
