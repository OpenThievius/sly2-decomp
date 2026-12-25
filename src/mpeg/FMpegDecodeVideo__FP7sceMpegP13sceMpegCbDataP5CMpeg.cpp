// SPDX-License-Identifier: GPL-3.0-or-later
#include "cmpeg.h"

extern "C" int CMpeg_CbDemuxed(CMpeg *, int);
extern "C" void *memset(void *, int, unsigned);
extern char D_002D4220[]; /* the vtable of CQueueOutputIpu */

/* what CMpeg_CbDemuxed gives */
enum {
    MOVIE_FEED_RINGS_FULL = 1,
    MOVIE_FEED_END = 2
};

#define IPU_TRANSFER_BYTES 0x1000
#define IPU_PADDING_BYTES 0x40

/* The decoder's callback when it waits for input: gathers a transfer's worth of video, or pads the end of the stream with zeros,
   and sends it to the IPU. */
extern "C" int FMpegDecodeVideo__FP7sceMpegP13sceMpegCbDataP5CMpeg(sceMpeg *, sceMpegCbData *, CMpeg *mpeg)
{
    void *work[16]; /* the padding, then the IPU's queue output, which is only a vtable pointer */
    while (mpeg->qVideo.cbData <= IPU_TRANSFER_BYTES - 1) {
        int feedResult = CMpeg_CbDemuxed(mpeg, 1);
        if (feedResult == MOVIE_FEED_END) {
            memset(work, 0, IPU_PADDING_BYTES);
            mpeg->qVideo.CbFill(IPU_PADDING_BYTES - (mpeg->qVideo.cbData % 0x20), (u8 *)work);
            break;
        }
        if (feedResult == MOVIE_FEED_RINGS_FULL)
            mpeg->audio.Update();
    }
    work[0] = D_002D4220;
    mpeg->qVideo.FreeDrain(0);
    mpeg->qVideo.CbDrain(0, (CQueueOutput *)work);
    return 1;
}
