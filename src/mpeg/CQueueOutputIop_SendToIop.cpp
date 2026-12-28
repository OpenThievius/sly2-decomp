// SPDX-License-Identifier: GPL-3.0-or-later
#include "cmpeg.h"

/* one transfer to the IOP's memory, as sceSifSetDma takes it */
struct SIFDMA { void *source; char *destination; int size; int attributes; };

/* cmpeg.h's CQueueOutputIop under the name this function takes it by; cbTotal is the bytes sent since the reset */
struct QUEUE : CQueueOutputIop {};

extern "C" void FlushCache(int);
extern "C" unsigned int sceSifSetDma(SIFDMA *, int);
extern "C" int sceSifDmaStat(unsigned int);
extern "C" void func_00232FE8(int, int);

#define AUDIO_FORMAT_CHANNEL_BLOCKS 0x10 /* the audio goes to the IOP in 1 KiB blocks of one channel, ADPCM */
#define AUDIO_BLOCK_BYTES 0x400
#define AUDIO_BLOCKS_PER_BUFFER 4 /* of one channel */
#define AUDIO_CHANNEL_BUFFER_BYTES 0x1000

/* Copies a piece of audio to the IOP and waits for it to arrive. Audio in channel blocks goes to the start of the buffer, and the
   IOP is told (func_00232FE8) which channel's block it is. */
extern "C" int CQueueOutputIop_SendToIop(QUEUE *queue, int byteCount, void *source)
{
    int destinationOffset = 0;
    if (queue->wfmt != AUDIO_FORMAT_CHANNEL_BLOCKS)
        destinationOffset = queue->ibWrite;
    SIFDMA transfer;
    transfer.source = source;
    transfer.destination = (char *)queue->pbIop + destinationOffset;
    transfer.size = byteCount;
    transfer.attributes = 0;
    FlushCache(0);
    unsigned int id = sceSifSetDma(&transfer, 1);
    int status;
    do {
        status = sceSifDmaStat(id);
    } while (status >= 0);
    if (queue->wfmt == AUDIO_FORMAT_CHANNEL_BLOCKS) {
        int block = queue->cbTotal / AUDIO_BLOCK_BYTES;
        int channelCount = queue->cChannel;
        int blockInBuffer = block / channelCount % AUDIO_BLOCKS_PER_BUFFER;
        int channel = block % channelCount;
        func_00232FE8(byteCount, blockInBuffer * AUDIO_BLOCK_BYTES + channel * AUDIO_CHANNEL_BUFFER_BYTES);
    }
    return byteCount;
}
