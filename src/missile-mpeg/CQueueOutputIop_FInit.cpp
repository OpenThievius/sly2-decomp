// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
#include "cmpeg.h"
struct HDR { u8 unknown_0x0[8]; int wfmt; int rate; int channels; int cbChunk; };
extern "C" int snd_PlaySoundVolPanPMPB(int, int, int, int, int, int);

#define AUDIO_FORMAT_CHANNEL_BLOCKS 0x10 /* the audio goes to the IOP in 1 KiB blocks of one channel, ADPCM */
#define AUDIO_BLOCK_BYTES 0x400
#define AUDIO_BLOCKS_PER_BUFFER 4 /* of one channel */

/* Takes the stream header's format and sets up the queue's buffer on the IOP; returns 0 when there is none. */
extern "C" int CQueueOutputIop_FInit(CQueueOutputIop *queue, HDR *hdr)
{
    queue->wfmt = hdr->wfmt;
    queue->rate = hdr->rate;
    queue->cChannel = hdr->channels;
    queue->cbChunk = hdr->cbChunk;
    if (queue->wfmt == AUDIO_FORMAT_CHANNEL_BLOCKS) {
        queue->cbBuffer = queue->cChannel * (AUDIO_BLOCK_BYTES * AUDIO_BLOCKS_PER_BUFFER);
        queue->pbIop = snd_PlaySoundVolPanPMPB(0x400, 0x1000, 0x400, 0, 2, 3);
    } else {
        queue->cbBuffer = 0x6000;
        queue->pbIop = snd_PlaySoundVolPanPMPB(0x6000, 0, 0x400, 0, 2, 2);
    }
    if (queue->pbIop < 0)
        return 0;
    queue->Reset();
    return 1;
}
