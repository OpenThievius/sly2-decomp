// SPDX-License-Identifier: GPL-3.0-or-later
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

extern "C" {
void CQueueOutputIop_Deinterleave(QUEUE *queue, int byteCount, char *data);
int CQueueOutputIop_SendToIop(QUEUE *queue, int byteCount, char *source);

#define AUDIO_FORMAT_CHANNEL_BLOCKS 0x10 /* the audio goes to the IOP in 1 KiB blocks of one channel, ADPCM */
#define AUDIO_BLOCK_BYTES 0x400
#define AUDIO_BLOCKS_PER_BUFFER 4 /* of one channel */

/* the flag byte of a 16-byte ADPCM frame (its second): a loop's start, its middle and its end */
#define ADPCM_LOOP_START 6
#define ADPCM_LOOP 2

/* Sends up to byteCount bytes to the IOP (as many as fit when it is 0 or less, in one piece) and gives how many went. Audio in channel
   blocks is split by channel first, and gets the loop flags that make each channel's part of the buffer play round. */
int CQueueOutputIop_CbWrite(QUEUE *queue, int byteCount, char *data)
{
    int written = 0;
    int left = byteCount;
    if (left <= 0 || queue->cbFree < left)
        left = queue->cbFree;
    if (queue->wfmt == AUDIO_FORMAT_CHANNEL_BLOCKS) {
        left &= -(queue->cChannel << 10);
        CQueueOutputIop_Deinterleave(queue, left, data);
    } else {
        left &= ~(AUDIO_BLOCK_BYTES - 1);
    }
    while (left != 0) {
        int roomToEnd = queue->cbBuffer - queue->ibWrite;
        int pieceBytes;
        if (left < roomToEnd)
            pieceBytes = left;
        else
            pieceBytes = roomToEnd;
        char *source = data + written;
        if (queue->wfmt == AUDIO_FORMAT_CHANNEL_BLOCKS) {
            pieceBytes = AUDIO_BLOCK_BYTES;
            int blockInBuffer = (queue->cbTotal / AUDIO_BLOCK_BYTES / queue->cChannel) % AUDIO_BLOCKS_PER_BUFFER;
            if (blockInBuffer == 0) {
                source[1] = ADPCM_LOOP_START;
                source[0x11] = ADPCM_LOOP;
            } else if (blockInBuffer == AUDIO_BLOCKS_PER_BUFFER - 1) {
                source[0x3F1] = blockInBuffer; /* 3, the flags of a loop's end */
            }
        }
        int sent = CQueueOutputIop_SendToIop(queue, pieceBytes, source);
        left -= sent;
        if (sent == 0)
            break;
        written += sent;
        int writeOffset = queue->ibWrite + sent;
        queue->ibWrite = writeOffset;
        queue->ibWrite = writeOffset % queue->cbBuffer;
        queue->cbQueued += sent;
        queue->cbFree -= sent;
        queue->cbTotal += sent;
        if (byteCount <= 0)
            break;
    }
    return written;
}
}
