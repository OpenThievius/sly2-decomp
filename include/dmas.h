/* SPDX-License-Identifier: GPL-3.0-or-later */
/* DMAS, the DMA tag buffer builder (src/dmas/StartupDma_file.cpp): a buffer from pbBase to pbMax, a cursor and the open cnt tag
   pbCnt (EndDmaCnt closes it). GIFS (gifs.h) and VIFS (vifs.h) derive from it. The vtable pointer sits at 0x18, after the
   fields: g++ 2.95 puts it after the own fields of the first class that declares a virtual, so DMAS is not a BASIC.
   The one virtual is EndPrim(int eop): EndDmaCnt calls it when fEndPrim is set, GIFS overrides it (retail's vtable at
   0x2CE488 holds func_00157798, a no-op, GIFS's at 0x2CF508 holds EndPrim__4GIFSi). Retail's GIFS code calls it as "Reserve"
   in the port's notes; it closes the open primitive, so EndPrim is the name that matches the vtable. C++ only. */
#ifndef SLY2_DMAS_H
#define SLY2_DMAS_H
#include "types.h"

struct DMAS {
    /* 0x00 */ u8 *pbMax;
    /* 0x04 */ u8 *pbBase;
    /* 0x08 */ u8 *pbCnt;
    /* 0x0C */ union {          /* the cursor, read as the width of the element each builder writes */
        u8 *pbCur;
        u32 *pwCur;
        s32 *piCur;
        f32 *pfCur;
        u64 *pdwCur;
        s64 *pllCur;
    };
    /* 0x10 */ s32 fPad;        /* EndDmaCnt: pad the cursor to a quadword */
    /* 0x14 */ s32 fEndPrim;    /* EndDmaCnt: call the virtual instead */
    /* 0x18 vptr */
    DMAS();
    void AddDmaCnt();
    void EndDmaCnt();
    virtual void EndPrim(int eop);
};

#if defined(__mips__)
typedef char check_DMAS_size[(sizeof(DMAS) == 0x1C) ? 1 : -1];
#endif

#ifdef __cplusplus
/* Functions that several sources call. */
extern "C" {
void AddDmaRet__4DMAS(DMAS *dmas);
void AllocateTempPacketBuffer(DMAS *dmas, int quadwordCount);
void Reset__4DMAS(DMAS *dmas);
}
#endif

#endif
