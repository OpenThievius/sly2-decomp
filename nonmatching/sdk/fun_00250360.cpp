/* SPDX-License-Identifier: GPL-3.0-or-later */
#include "mpeg.h"
#include "ee.h"

extern "C" {
void func_0024FA90(MPEGDEC *, const char *, unsigned int);
extern const char D_002AC570[];
void func_0024FC58(MPEGDEC *, int, int, int, int, int[2][2][2], int[2][2], int *);
void func_00252608(MPEGDEC *);

int func_00250360(MPEGDEC *decoder, int index, int enable, int flags, int type,
                   int vectors[2][2][2], int fieldSelect[2][2], int *dmvector) {
    int intra = flags & 1;
    int remainder = index % decoder->width;
    int quotient = index / decoder->width;
    int x = remainder << 4;
    int y = quotient << 4;
    MPEGMOTIONTABLE *table;
    if (intra) {
        while ((EE_REGISTER(volatile unsigned int, 0x1000D400) >> 8) & 1) {
        }
        decoder->buffers[decoder->bufferIndex].hasBlocks = 0;
    } else {
        if ((unsigned int)(type - 1) >= 3) {
            func_0024FA90(decoder, D_002AC570, type);
            decoder->field_0x12C = 1;
            return 0;
        }
        func_0024FC58(decoder, x, y, flags, type,
                      vectors, fieldSelect, dmvector);
        while ((EE_REGISTER(volatile unsigned int, 0x1000D400) >> 8) & 1) {
        }
        func_00252608(decoder);
        decoder->buffers[decoder->bufferIndex].hasBlocks = 1;
    }
    if (enable == 1 && (flags & 2))
        decoder->buffers[decoder->bufferIndex].field_0x134 = enable;
    else
        decoder->buffers[decoder->bufferIndex].field_0x134 = 0;
    decoder->buffers[decoder->bufferIndex].intra = intra;
    if (decoder->pictureStructure == 3) {
        table = decoder->motionTableFrame;
        decoder->buffers[decoder->bufferIndex].destination =
            (void *)(table->base + (remainder * table->stride + quotient) * 0x180);
    } else {
        if (decoder->pictureStructure == 2)
            table = decoder->motionTableField;
        else
            table = decoder->motionTableOther;
        decoder->buffers[decoder->bufferIndex].destination =
            (void *)(table->base + (remainder * table->stride + quotient) * 0x180);
    }
    return 1;
}
}
