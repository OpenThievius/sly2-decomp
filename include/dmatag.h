/* SPDX-License-Identifier: GPL-3.0-or-later */
/* DMATAG, one quadword of a packet written or read as two doublewords: a DMA tag (AddDmaRet, AddDmaEndTag) or a GIF tag, whose
   end-of-packet bit is in the low one (PqwVifsBitmapUpload). C and C++. */
#ifndef SLY2_DMATAG_H
#define SLY2_DMATAG_H
#include "types.h"

struct DMATAG {
    /* 0x0 */ s64 low;
    /* 0x8 */ s64 high;
};
#endif
