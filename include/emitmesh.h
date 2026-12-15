/* SPDX-License-Identifier: GPL-3.0-or-later */
/* EMITMESH: vertices, triangle indices and their accumulated normals, loaded from a BRX mesh. */
#ifndef SLY2_EMITMESH_H
#define SLY2_EMITMESH_H
#include "types.h"
struct EMITFACE {
    s32 vertex[3];
    f32 area;
};
struct EMITMESH {
    /* 0x00 */ s32 vertexCount;
    /* 0x04 */ QW *vertices;
    /* 0x08 */ s32 faceCount;
    /* 0x0C */ struct EMITFACE *faces;
    /* 0x10 */ QW *normals;
    /* 0x14 */ f32 area;
    u8 unknown_0x18[8];
    /* 0x20 */ QW center;
};
#ifdef __mips__
typedef char check_EMITMESH_center[((unsigned int)&((struct EMITMESH *)0)->center == 0x20) ? 1 : -1];
typedef char check_EMITFACE_size[(sizeof(struct EMITFACE) == 0x10) ? 1 : -1];
#endif
#endif
