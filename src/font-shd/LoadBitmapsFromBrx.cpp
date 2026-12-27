// SPDX-License-Identifier: GPL-3.0-or-later
#include "alloc.h"
#include "bmp.h"
extern "C" int B_003DCFF0;
extern "C" BMP *B_003DCFF4;
extern "C" int B_003DCF98;
extern "C" int ReadBufferedU16(void *);
extern "C" void *AllocateZeroedBackMemory(ALLOCREQ *);
extern "C" void LoadBitmap(void *, BMP *);

/* Loads the bitmap table (B_003DCFF0 entries at B_003DCFF4), then leaves in B_003DCF98 the larger of the number of bitmaps of
   bmpk 1 and the number of the others. */
extern "C" void LoadBitmapsFromBrx(void *pbis)
{
    B_003DCFF0 = ReadBufferedU16(pbis);
    ALLOCREQ request;
    request.cb = B_003DCFF0 * sizeof(BMP);
    request.cbAlign = 0x10;
    B_003DCFF4 = (BMP *)AllocateZeroedBackMemory(&request);
    B_003DCF98 = 0;
    for (int ibmp = 0; ibmp < B_003DCFF0; ibmp++) {
        LoadBitmap(pbis, &B_003DCFF4[ibmp]);
        if (B_003DCFF4[ibmp].bmpk == 1)
            B_003DCF98 += 1;
    }
    if (B_003DCF98 < B_003DCFF0 - B_003DCF98)
        B_003DCF98 = B_003DCFF0 - B_003DCF98;
}
