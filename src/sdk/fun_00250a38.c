// SPDX-License-Identifier: GPL-3.0-or-later
#include "types.h"
#include "mpeg.h"
extern const char RO_STR_002AC598[];
void _Error(MPEGDEC *decoder, const char *message);
void CopyMpegBlock(void *destination, void *source);
void AddMpegBlock(void *destination, void *scratch, void *source);

void func_00250A38(MPEGDEC *decoder, int index) {
    int blockIndex;
    if (decoder->buffers[index].hasBlocks) {
        for (blockIndex = 0; blockIndex < decoder->buffers[index].blockCount; blockIndex++) {
            decoder->buffers[index].inverseQuantize[blockIndex](&decoder->buffers[index].blocks[blockIndex]);
            decoder->buffers[index].inverseTransform[blockIndex](&decoder->buffers[index].blocks[blockIndex + 4]);
        }
    }
    if (decoder->buffers[index].intra && decoder->buffers[index].noCoefficients) {
        _Error(decoder, RO_STR_002AC598);
    }
    if (decoder->buffers[index].intra) {
        CopyMpegBlock(decoder->buffers[index].destination, decoder->buffers[index].coefficients);
    } else if (decoder->buffers[index].noCoefficients) {
        CopyMpegBlock(decoder->buffers[index].destination, decoder->output);
    } else {
        AddMpegBlock(decoder->buffers[index].destination, decoder->output, decoder->buffers[index].coefficients);
    }
}
