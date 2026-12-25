// SPDX-License-Identifier: GPL-3.0-or-later
/* one transfer to the IOP's memory, as sceSifSetDma takes it */
struct SIFDMA { void *source; char *destination; int size; int attributes; };

/* the IOP's sound buffer as a queue: CQueueOutputIop of cmpeg.h, whose 0x2C is here cbTotal, the bytes sent since the reset */
struct QUEUE {
    int unknown_0x0;
    int wfmt;
    int rate;
    int cChannel;
    int cbChunk;
    char *pbIop;
    int cbBuffer;
    int ibWrite;
    int ibRead;
    int cbFree;
    int cbQueued;
    int cbTotal;
};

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
// 0x1B2DB8. Retail's wait loop holds two nops between `jal sceSifDmaStat` (and its delay slot) and `bgez`: that is the assembler's
// short-loop padding (ps2eeas pads the backward loop), not source; a plain do/while gives them. The ADPCM tail's registers
// (cbTotal in $a1, -1 in $t0, quotient in $v0) come from `blockInBuffer` holding `block / channelCount % 4` as one user variable: with the
// modulo applied at the use instead, local-alloc ties the subtraction to the quotient and every register shifts.
int CQueueOutputIop_SendToIop(QUEUE *queue, int byteCount, void *source)
{
    int destinationOffset = 0;
    if (queue->wfmt != AUDIO_FORMAT_CHANNEL_BLOCKS)
        destinationOffset = queue->ibWrite;
    SIFDMA transfer;
    transfer.source = source;
    transfer.destination = queue->pbIop + destinationOffset;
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
