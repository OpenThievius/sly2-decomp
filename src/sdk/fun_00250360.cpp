// SPDX-License-Identifier: GPL-3.0-or-later
#include "types.h"
extern "C" {
struct MpegFrameBuffer {
    int address;
    u8 unknown_0x4[0x10 - 0x4];
    int heightInMacroblocks;
};
struct MpegSlot {
    int target;
    u8 unknown_0x4[0x8 - 0x4];
    int intra;
    int forced;
    int predicted;
    u8 unknown_0x14[0x140 - 0x14];
};
struct MpegDecoder {
    u8 unknown_0x0[0x12C];
    int failed;
    u8 unknown_0x130[0x13C - 0x130];
    int widthInMacroblocks;
    u8 unknown_0x140[0x184 - 0x140];
    int pictureStructure;
    u8 unknown_0x188[0x1D0 - 0x188];
    MpegFrameBuffer *frameTarget;
    u8 unknown_0x1D4[0x1E0 - 0x1D4];
    MpegFrameBuffer *topFieldTarget;
    u8 unknown_0x1E4[0x1F0 - 0x1E4];
    MpegFrameBuffer *bottomFieldTarget;
    u8 unknown_0x1F4[0x6C8 - 0x1F4];
    MpegSlot slots[1];
    u8 unknown_0x808[0x820 - 0x808];
    int slotIndex;
};
void func_0024FA90(MpegDecoder *mpeg, const char *format, ...);
void func_0024FC58(MpegDecoder *mpeg, int x, int y, int macroblockType, int motionType, int vectors[2][2][2], int fieldSelect[2][2],
                   int *dmvector);
void func_00252608(MpegDecoder *mpeg);

int func_00250360(MpegDecoder *mpeg, int macroblockAddress, int addressIncrement, int macroblockType, int motionType, int vectors[2][2][2],
                  int fieldSelect[2][2], int *dmvector) {
    int row = macroblockAddress / mpeg->widthInMacroblocks;
    int column = macroblockAddress % mpeg->widthInMacroblocks;
    int intra = macroblockType & 1;
    int y = row << 4;
    int x = column << 4;
    if (intra) {
        while ((*(volatile u32 *)0x1000D400 >> 8) & 1) {
        }
        mpeg->slots[mpeg->slotIndex].predicted = 0;
    } else {
        if ((u32)(motionType - 1) >= 3) {
            func_0024FA90(mpeg, "Invalid modion type -- ignored(%d)", motionType);
            mpeg->failed = 1;
            return 0;
        }
        func_0024FC58(mpeg, x, y, macroblockType, motionType, vectors, fieldSelect, dmvector);
        while ((*(volatile u32 *)0x1000D400 >> 8) & 1) {
        }
        func_00252608(mpeg);
        mpeg->slots[mpeg->slotIndex].predicted = 1;
    }
    if (addressIncrement == 1 && (macroblockType & 2)) {
        mpeg->slots[mpeg->slotIndex].forced = addressIncrement;
    } else {
        mpeg->slots[mpeg->slotIndex].forced = 0;
    }
    mpeg->slots[mpeg->slotIndex].intra = intra;
    if (mpeg->pictureStructure == 3) {
        mpeg->slots[mpeg->slotIndex].target =
            mpeg->frameTarget->address + (column * mpeg->frameTarget->heightInMacroblocks + row) * 0x180;
    } else {
        MpegFrameBuffer *field = mpeg->pictureStructure == 2 ? mpeg->bottomFieldTarget : mpeg->topFieldTarget;
        mpeg->slots[mpeg->slotIndex].target = field->address + (column * field->heightInMacroblocks + row) * 0x180;
    }
    return 1;
}
}
