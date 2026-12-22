// SPDX-License-Identifier: GPL-3.0-or-later
#include "types.h"
#include "ps2inline.h"
#include "vu0inline.h"
struct Mat3_22C8C0 { QW row[3]; };


void *memcpy(void *, const void *, unsigned int);
extern "C" {
void LoadRotateMatrixEuler__FP6VECTORP7MATRIX3(void *, QW);
void *__as__6VECTORG9VU_VECTOR(void *, QW);
char *BuildXfLocalMatrix(char *dest, char *source, QW vec) {
    switch (*(unsigned *)(source + 0x94)) {
    case 1: case 4: case 5: case 9: case 10: {
        memcpy(dest, source, 0x40);
        float z = LaneZInGeneralRegister(vec);
        float y = LaneYInGeneralRegister(vec);
        StoreLaneXWord(dest + 0x30, vec);
        *(float *)(dest + 0x34) = y;
        *(float *)(dest + 0x38) = z;
        break;
    }
    case 2: case 3:
        memcpy(dest, source, 0x40);
        break;
    case 6: case 7: {
        Mat3_22C8C0 rotation;
        LoadRotateMatrixEuler__FP6VECTORP7MATRIX3(&rotation, vec);
        __as__6VECTORG9VU_VECTOR(dest + 0x30, *(QW *)(source + 0x30));
        *(Mat3_22C8C0 *)dest = rotation;
        *(float *)(dest + 0x3C) = 1.0f;
        *(int *)(dest + 0x2C) = 0;
        *(int *)(dest + 0x1C) = 0;
        *(int *)(dest + 0xC) = 0;
        break;
    }
    case 11: {
        memcpy(dest, source, 0x40);
        float z = LaneZInGeneralRegister(vec);
        float y = LaneYInGeneralRegister(vec);
        StoreLaneXWord(dest + 0x10, vec);
        *(float *)(dest + 0x20) = y;
        *(float *)(dest + 0x24) = z;
        break;
    }
    case 12: {
        memcpy(dest, source, 0x40);
        float z = LaneZInGeneralRegister(vec);
        float y = LaneYInGeneralRegister(vec);
        StoreLaneXWord(dest + 0x0, vec);
        *(float *)(dest + 0x14) = y;
        *(float *)(dest + 0x28) = z;
        break;
    }
    case 0: case 8: case 13: case 14: case 15:
        break;
    }
    return dest;
}
}
