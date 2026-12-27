/* SPDX-License-Identifier: GPL-3.0-or-later */
/* The GS registers the packet builders write through A+D data, and the fields of the two that are packed by hand. Public hardware
   names. No types.h: FillShaders declares its own QW. C and C++. */
#ifndef SLY2_GSREG_H
#define SLY2_GSREG_H

enum GSREG {
    GSREG_RGBAQ = 0x01,
    GSREG_TEX0_1 = 0x06,
    GSREG_CLAMP_1 = 0x08,
    GSREG_TEX1_1 = 0x14,
    GSREG_XYOFFSET_1 = 0x18,
    GSREG_FOGCOL = 0x3D,
    GSREG_TEXFLUSH = 0x3F,
    GSREG_SCISSOR_1 = 0x40,
    GSREG_ALPHA_1 = 0x42,
    GSREG_TEST_1 = 0x47,
    GSREG_FRAME_1 = 0x4C,
    GSREG_ZBUF_1 = 0x4E,
    GSREG_FINISH = 0x61
};

/* the register descriptor of a GIF tag that takes A+D data */
#define GIF_REG_AD 0xE

#define GS_TEST(ate, atst, aref, afail, date, datm, zte, ztst)                                                          \
    ((unsigned long)(ate) | ((unsigned long)(atst) << 1) | ((unsigned long)(aref) << 4) |                                \
     ((unsigned long)(afail) << 12) | ((unsigned long)(date) << 14) | ((unsigned long)(datm) << 15) |                    \
     ((unsigned long)(zte) << 16) | ((unsigned long)(ztst) << 17))
#define GS_ALPHA(a, b, c, d, fix)                                                                                         \
    ((unsigned long)(a) | ((unsigned long)(b) << 2) | ((unsigned long)(c) << 4) | ((unsigned long)(d) << 6) |             \
     ((unsigned long)(fix) << 32))
#endif
