// SPDX-License-Identifier: GPL-3.0-or-later
#include "types.h"
#include "mpeg.h"

extern void func_0024FA38(MPEGDEC *, const char *);
extern const char RO_STR_002AC5F0[];

int func_00252398(MPEGDEC *decoder, int *first, int *second, int *third, int *flags)
{
    int result = 1;
    decoder->buffers[decoder->bufferIndex].noCoefficients = 1;
    decoder->resetDcPredictor = 1;
    if (decoder->pictureCodingType == 2) {
        first[5] = 0;
        first[4] = 0;
        first[0] = first[1] = 0;
    }
    if (decoder->pictureStructure == 3) {
        second[0] = 2;
    } else {
        second[0] = result;
        third[0] = third[1] = (decoder->pictureStructure == 2);
    }
    if (decoder->pictureCodingType == 1) {
        func_0024FA38(decoder, RO_STR_002AC5F0);
        result = 0;
    }
    *flags &= -2;
    return result;
}
