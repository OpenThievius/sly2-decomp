// SPDX-License-Identifier: GPL-3.0-or-later
#include "types.h"
#include "alloc.h"
#include "cmpeg.h"
#include "stackframe.h"

extern "C" {
void *PvAllocStackImpl__Fi(ALLOCREQ *);
void CopyAb__FPvT0Ui(void *, void *, unsigned);

#define AUDIO_FORMAT_CHANNEL_BLOCKS 0x10 /* the audio goes to the IOP in 1 KiB blocks of one channel, ADPCM */
#define AUDIO_BLOCK_BYTES 0x400

/* Rearranges interleaved audio in place: every group of one block per channel comes in as short chunks of each channel in turn and leaves
   with each channel's data in a block of its own. */
void CQueueOutputIop_Deinterleave(CQueueOutputIop *queue, int byteCount, char *data)
{
    char frame[0x10];
    ALLOCREQ request;
    int format = queue->wfmt;
    if (format == AUDIO_FORMAT_CHANNEL_BLOCKS && queue->cChannel != 1) {
        CStackFrame_Construct(frame);
        char *group = data;
        int groupBytes = queue->cChannel << 10;
        request.cb = groupBytes;
        ALLOCREQ *requestPointer = &request;
        requestPointer->cbAlign = format; /* 0x10 too */
        char *splitGroup = (char *)PvAllocStackImpl__Fi(requestPointer);
        int left = byteCount;
        while (left != 0) {
            {
                int channel = 0;
                int chunkInChannel = 0;
                int offset = 0;
                while (offset < groupBytes) {
                    int chunkBytes = queue->cbChunk;
                    int channelOffset = channel << 10;
                    channel++;
                    CopyAb__FPvT0Ui(splitGroup + (channelOffset + chunkInChannel * chunkBytes), group + offset, chunkBytes);
                    if (!(channel < queue->cChannel)) {
                        chunkInChannel++;
                        channel = 0;
                    }
                    offset += queue->cbChunk;
                }
                char *destination = group;
                CopyAb__FPvT0Ui(destination, splitGroup, groupBytes);
                group += groupBytes;
            }
            left -= groupBytes;
        }
        CStackFrame_Destructor(frame, 2);
    }
}
}
