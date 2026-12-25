// SPDX-License-Identifier: GPL-3.0-or-later
#include "cmpeg.h"

extern "C" int func_00233018();
extern "C" unsigned func_00232FC0();

#define AUDIO_FORMAT_CHANNEL_BLOCKS 0x10 /* the audio goes to the IOP in 1 KiB blocks of one channel, ADPCM */
#define AUDIO_BLOCK_BYTES 0x400

/* Asks the IOP how far it has played and works out the queue's read offset, free and queued bytes. */
extern "C" void CQueueOutputIop_Update(CQueueOutputIop *queue)
{
    if (queue->wfmt == AUDIO_FORMAT_CHANNEL_BLOCKS) {
        int played = func_00233018() * queue->cChannel;
        if (played >= 0) {
            int bufferBytes = queue->cbBuffer;
            if (bufferBytes >= played) {
                int readOffset = played % bufferBytes;
                queue->ibRead = readOffset;
                if (readOffset == queue->ibWrite) {
                    queue->cbFree = bufferBytes;
                } else {
                    int freeBytes = (readOffset - queue->ibWrite) + bufferBytes;
                    queue->cbFree = freeBytes;
                    queue->cbFree = freeBytes % bufferBytes;
                }
            }
        }
        queue->cbQueued = queue->cbBuffer - queue->cbFree;
    } else {
        unsigned playAddress = func_00232FC0();
        int bufferAddress = queue->pbIop;
        int writeOffset = queue->ibWrite;
        int bufferBytes = queue->cbBuffer;
        /* a block stays free between the play position and the write position */
        int aheadOfWrite = (int)(playAddress & 0xffffff) - bufferAddress - writeOffset - AUDIO_BLOCK_BYTES;
        int ahead = aheadOfWrite + bufferBytes;
        queue->cbFree = ahead;
        int freeBytes = ahead % bufferBytes;
        queue->cbFree = freeBytes;
        int queuedBytes = bufferBytes - freeBytes;
        queue->cbQueued = queuedBytes;
        int readOffset = (writeOffset - queuedBytes) + bufferBytes;
        queue->ibRead = readOffset;
        queue->ibRead = readOffset % bufferBytes;
    }
}
