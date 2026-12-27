/* SPDX-License-Identifier: GPL-3.0-or-later */
/* VIFS, the VIF packet builder (src/vifs/__4VIFS_file.cpp): a DMAS (dmas.h) with the unpack mask and one state word after it. It
   overrides nothing: retail's constructor stores DMAS's vtable (0x2CE488). The constructor sets fPad (the cursor is kept
   quadword padded), where GIFS sets fEndPrim. C++ only. */
#ifndef SLY2_VIFS_H
#define SLY2_VIFS_H
#include "dmas.h"

/* the VIF unpack formats (the command's vn and vl bits) */
enum UPK {
    UPK_S_32 = 0x0,
    UPK_V2_32 = 0x4,
    UPK_V3_32 = 0x8,
    UPK_V3_16 = 0x9,
    UPK_V3_8 = 0xA,
    UPK_V4_32 = 0xC,
    UPK_V4_8 = 0xE,
    UPK_S_8_MASKED = 0x12,   /* bit 4 is the command's m bit: unpack through the mask */
    UPK_V2_16_MASKED = 0x15
};
struct GIFS;

struct VIFS : DMAS {
    /* 0x1C */ unsigned mask;    /* AddVifStmask stores it, VIFS_AddUnpackCommand tests it for the unpack command's m bit (0x10000000), ctor clears it */
    /* 0x20 */ s32 field_0x20;
    VIFS();
    virtual void EndPrim(int eop); /* DMAS's, redeclared and never defined: its absence keeps g++ 2.95 from emitting a vtable of VIFS's own with the
                                      constructor; retail shares DMAS's (0x2CE488, _vt$4VIFS in symbol_addrs.txt) */
    void Align(int align);
    void AddVifBaseOffset(int base, int offset);
    void AddVifMscal(void *program);
    void AddVifStcycl(int wl, int cl);
    void AddVifStmask(unsigned maskValue);
    void UnpackHelper(UPK upk, int c, int uAddr, int *pcb, unsigned **ppb);
    void AddVifUnpack(UPK upk, int c, void *pvSrc, int uAddr);
    void AddVifUnpackRefs(UPK upk, int c, void *pvSrc, int uAddr, void ***pprefs);
    void AddVifDirect(int, QW *, int);
    void AddVifGifs(struct GIFS *gifs);
};

#if defined(__mips__)
typedef char check_VIFS_size[(sizeof(VIFS) == 0x24) ? 1 : -1];
#endif
#endif
