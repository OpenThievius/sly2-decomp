// SPDX-License-Identifier: GPL-3.0-or-later
#include "types.h"
#include "alloc.h"
#include "cmpeg.h"
#include "stackframe.h"

extern "C" {
void *AllocateBackMemory(ALLOCREQ *);
void CopyAb__FPvT0Ui(void *, void *, unsigned);

#define AUDIO_FORMAT_CHANNEL_BLOCKS 0x10 /* the audio goes to the IOP in 1 KiB blocks of one channel, ADPCM */
#define AUDIO_BLOCK_BYTES 0x400

/* Rearranges interleaved audio in place: every group of one block per channel comes in as short chunks of each channel in turn and leaves
   with each channel's data in a block of its own. */
void CQueueOutputIop_Deinterleave(CQueueOutputIop *queue, int byteCount, char *data)
{
    CSTACKFRAME frame;
    ALLOCREQ request;
    if (queue->wfmt == AUDIO_FORMAT_CHANNEL_BLOCKS && queue->cChannel != 1) {
        CStackFrame_Construct(&frame);
        char *group = data;
        int groupBytes = queue->cChannel * AUDIO_BLOCK_BYTES;
        request.cb = groupBytes;
        ALLOCREQ *prequest = &request;
        prequest->cbAlign = 0x10;
        char *splitGroup = (char *)AllocateBackMemory(prequest);
        int left = byteCount;
        while (left != 0) {
            int channel = 0;
            int chunkInChannel = 0;
            for (int offset = 0; offset < groupBytes; offset += queue->cbChunk) {
                int chunkBytes = queue->cbChunk;
                int channelOffset = channel * AUDIO_BLOCK_BYTES;
                channel++;
                CopyAb__FPvT0Ui(splitGroup + (channelOffset + chunkInChannel * chunkBytes), group + offset, chunkBytes);
                if (channel >= queue->cChannel) {
                    chunkInChannel++;
                    channel = 0;
                }
            }
            CopyAb__FPvT0Ui(group, splitGroup, groupBytes);
            group += groupBytes;
            left -= groupBytes;
        }
        CStackFrame_Destructor(&frame, 2);
    }
}
}
