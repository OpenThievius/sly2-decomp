/* SPDX-License-Identifier: GPL-3.0-or-later */
/* ROGWINDOW: one 0x28-byte window record of the array at 0x3E1A78 (g_sw_arogwindow): RenderRogWindow reads its size, clear packet and camera,
   func_001BEE10 divides by its size to index a table. C and C++. */
#ifndef SLY2_ROGWINDOW_H
#define SLY2_ROGWINDOW_H
#include "types.h"

struct RTALO;

struct ROGWINDOW {
    /* 0x00 */ s32 width;
    /* 0x04 */ s32 height;
    /* 0x08 */ u64 tex0;        /* the GS TEX0 value of the window's render target */
    /* 0x10 */ s32 cqwTarget;   /* the packet that clears the target and draws into it */
    /* 0x14 */ QW *aqwTarget;
    /* 0x18 */ s32 cqwTexture;  /* the packet that selects the target as the texture */
    /* 0x1C */ QW *aqwTexture;
    /* 0x20 */ struct RTALO *pcamobj; /* the RTALO shown in the window, 0 while it is free */
    u8 unknown_0x24[0x4];
};

#ifdef __cplusplus
/* Functions that several sources call. */
struct VIFS;

extern "C" {
void RenderRogWindow(ROGWINDOW *pwindow, VIFS *pvifs);
}
#endif

#endif
