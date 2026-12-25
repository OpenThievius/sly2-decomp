// SPDX-License-Identifier: GPL-3.0-or-later
#include "cmpeg.h"

extern "C" int CMpeg_CbDemuxed(CMpeg *, int);

/* The decoder's callback while it converts a picture: feeds the rings and the sound. */
extern "C" int FMpegBackground(sceMpeg *, sceMpegCbData *, CMpeg *mpeg)
{
    CMpeg_CbDemuxed(mpeg, 0);
    mpeg->audio.Update();
    return 1;
}
