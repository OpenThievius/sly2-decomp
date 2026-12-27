/* SPDX-License-Identifier: GPL-3.0-or-later */
/* The DMA tags and VIF codes of the movie drawing packets, and the helpers that write them through a VIFS. C++ only. */
#ifndef SLY2_VIFPACKET_H
#define SLY2_VIFPACKET_H
#include "vifs.h"

#define DMA_TAG_CNT 0x10000000  // the tag's data follows it
#define DMA_TAG_RET 0x60000000  // back after the CALL tag
#define VIF_CODE_FLUSH 0x11000000
#define VIF_CODE_FLUSHA 0x13000000
#define VIF_CODE_MSCAL 0x14000000
#define VIF_CODE_DIRECT 0x50000000  // the quadwords that follow go to the GIF
/* unpacks count quadwords, unsigned, to the address in VU1's current buffer */
#define VIF_UNPACK_V4_32(count, address) (0x6C00C000 | ((count) << 16) | (address))

/* fills with NOPs up to the next quadword */
static inline void PadVif(VIFS *pv)
{
    while ((sptr)pv->pbCur & 0xF) {
        *(int *)pv->pbCur = 0;
        pv->pbCur = pv->pbCur + 4;
    }
}

static inline void AddVifTag(VIFS *pv, s64 tag)
{
    *(s64 *)pv->pbCur = tag;
    pv->pbCur += 0x10;
}

/* the word copy of VIFS::AddVifUnpack: the remainder first, then four words a step */
static inline void CopyVifWords(int *to, int *from, int count)
{
    int rest = count & 3;
    int blocks = count - rest;
    int i;
    if (rest != 0) {
        i = rest;
        do {
            *to++ = *from++;
        } while (--i != 0);
    }
    i = 0;
    if (blocks > 0) {
        do {
            int w0 = from[0]; int w1 = from[1]; int w2 = from[2]; int w3 = from[3];
            i += 4;
            to[0] = w0; to[1] = w1; to[2] = w2; to[3] = w3;
            from += 4;
            to += 4;
        } while (i < blocks);
    }
}

static inline void AddVifUnpackWords(VIFS *pv, int code, int *from, int count)
{
    *(int *)pv->pbCur = code;
    pv->pbCur += 4;
    CopyVifWords((int *)pv->pbCur, from, count);
    pv->pbCur += count * 4;
}

#endif
