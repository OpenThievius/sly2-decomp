// SPDX-License-Identifier: GPL-3.0-or-later
#include "types.h"
#include "mpeg.h"
extern "C" {
void func_0024FA90(MPEGDEC *mpeg, const char *format, ...);
void CompensateMacroblockMotion(MPEGDEC *mpeg, int x, int y, int macroblockType, int motionType, int vectors[2][2][2], int fieldSelect[2][2],
                   int *dmvector);
void StartMotionDma(MPEGDEC *mpeg);

int DecodeMpegMacroblock(MPEGDEC *mpeg, int macroblockAddress, int addressIncrement, int macroblockType, int motionType, int vectors[2][2][2],
                  int fieldSelect[2][2], int *dmvector) {
    int row = macroblockAddress / mpeg->width;
    int column = macroblockAddress % mpeg->width;
    int intra = macroblockType & 1;
    int y = row << 4;
    int x = column << 4;
    if (intra) {
        while ((*(volatile u32 *)0x1000D400 >> 8) & 1) {
        }
        mpeg->buffers[mpeg->bufferIndex].hasBlocks = 0;
    } else {
        if ((u32)(motionType - 1) >= 3) {
            func_0024FA90(mpeg, "Invalid modion type -- ignored(%d)", motionType);
            mpeg->field_0x12C = 1;
            return 0;
        }
        CompensateMacroblockMotion(mpeg, x, y, macroblockType, motionType, vectors, fieldSelect, dmvector);
        while ((*(volatile u32 *)0x1000D400 >> 8) & 1) {
        }
        StartMotionDma(mpeg);
        mpeg->buffers[mpeg->bufferIndex].hasBlocks = 1;
    }
    if (addressIncrement == 1 && (macroblockType & 2)) {
        mpeg->buffers[mpeg->bufferIndex].field_0x134 = addressIncrement;
    } else {
        mpeg->buffers[mpeg->bufferIndex].field_0x134 = 0;
    }
    mpeg->buffers[mpeg->bufferIndex].intra = intra;
    if (mpeg->pictureStructure == 3) {
        mpeg->buffers[mpeg->bufferIndex].destination =
            (void *)(mpeg->framePictures[2]->address + (column * mpeg->framePictures[2]->macroblockHeight + row) * 0x180);
    } else {
        MPEGPICTURE *field = mpeg->pictureStructure == 2 ? mpeg->bottomPictures[2] : mpeg->topPictures[2];
        mpeg->buffers[mpeg->bufferIndex].destination = (void *)(field->address + (column * field->macroblockHeight + row) * 0x180);
    }
    return 1;
}
}
