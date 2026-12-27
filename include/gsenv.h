/* SPDX-License-Identifier: GPL-3.0-or-later */
/* The GS's double buffer, DBUFF, the 0x230-byte .bss object at 0x2DEB80 that sceGsSetDefDBuff fills and sceGsSwapDBuff, sceGsPutDispEnv and
   sceGsPutDrawEnv read: the two display environments, then two draw packets (a GIF tag and the draw environment's registers: sceGsPutDrawEnv
   takes the packet, sceGsSetHalfOffset the registers behind its tag). Retail's names for the parts are addresses: B_002DEBD0 is tag0 (0x50),
   B_002DEBE0 env0 (0x60), B_002DECC0 env0.tagNext (0x140), g_2decd0 env0 + 1 (0x150). The record and its parts are named after what
   sceGsSetDefDBuff and the draw-environment functions do; the fields are the GS's public register map. C++ only,
   but for GsCrtState. */
#ifndef SLY2_GSENV_H
#define SLY2_GSENV_H
#include "types.h"

/* State returned by sceGsGetGParam. */
struct GsCrtState { s16 interlace; s16 mode; s16 ffmode; s16 revision; s32 handlerId; s32 handlerCookie; };

#ifdef __cplusplus

struct GsPmode { u32 en1 : 1; u32 en2 : 1; u32 crtmd : 3; u32 mmod : 1; u32 amod : 1; u32 slbg : 1; u32 alp : 8; u32 rest : 16; u32 hi : 32; };

struct GsDispFb { u32 fbp : 9; u32 fbw : 6; u32 psm : 5; u32 pad0 : 12; u32 dbx : 11; u32 dby : 11; u32 pad1 : 10; };

struct GsDisplay { u32 dx : 12; u32 dy : 11; u32 magh : 4; u32 magv : 2; u32 pad0 : 3; u32 dw : 12; u32 dh : 11; u32 pad1 : 9; };

struct DISPENV {
    union { GsPmode pmode; u64 pmodeValue; };
    u64 smode2;
    union { GsDispFb dispfb; u64 dispfbValue; };
    union { GsDisplay display; u64 displayValue; };
    u64 bgcolor;
};

struct GSFRAME {
    u64 FBP : 9;
    u64 pad0 : 7;
    u64 FBW : 6;
    u64 pad1 : 2;
    u64 PSM : 6;
    u64 pad2 : 2;
    u64 FBMSK : 32;
};

union GSFRAMEU { GSFRAME f; u64 ul; };

/* sceGsDrawEnv1 as sceGsSetDefDrawEnv fills it: each register is followed by its A+D address word (0x4C, 0x4E, 0x18, 0x40, 0x1A, 0x46,
   0x45, 0x47); then the clear packet (0x60 bytes) and the next packet's GIF tag that sceGsSetDefDBuff lays out */
struct DRAWENV {
    GSFRAMEU frame; s64 frameAddress;
    s64 zbuf; s64 zbufAddress;
    s64 xyoffset; s64 xyoffsetAddress;
    s64 scissor; s64 scissorAddress;
    /* 0x40 */ s64 prmodecont; s64 prmodecontAddress;    /* sceGsSetDefDrawEnv sets bit 0 (address 0x1A) */
    /* 0x50 */ s64 colclamp; s64 colclampAddress;        /* the same (address 0x46) */
    /* 0x60 */ s64 dthe; s64 dtheAddress;                /* the same: bit 0 set from the pixel format (address 0x45) */
    s64 test; s64 testAddress;
    u8 unknown_0x80[0xE0 - 0x80];
    /* 0xE0 */ QW tagNext;       /* the GIF tag of the packet after this one: a draw packet is 0xF0 bytes, so env + 1 is the other environment */
};


struct DBUFF {
    /* 0x00 */ DISPENV disp[2];
    /* 0x50 */ QW tag0;         /* the GIF tag of the first draw packet (B_002DEBD0): sceGsPutDrawEnv takes the packet from here */
    /* 0x60 */ DRAWENV env0;    /* its registers (B_002DEBE0); env0 + 1 (0x150, g_2decd0) is the second packet's, behind its tag env0.tagNext (0x140, B_002DECC0) */
    u8 unknown_0x150[0xE0];    /* the second packet's registers and clear packet; its own tagNext would be the 0x10 bytes after the object */
};

#if defined(__mips__)
typedef char check_DISPENV_size[(sizeof(DISPENV) == 0x28) ? 1 : -1];
typedef char check_DRAWENV_size[(sizeof(DRAWENV) == 0xF0) ? 1 : -1];
typedef char check_DBUFF_size[(sizeof(DBUFF) == 0x230) ? 1 : -1];
#endif
#endif
#endif
