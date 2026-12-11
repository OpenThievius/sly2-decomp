// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
#include "dmachannel.h"
#include "ee.h"
#include "dmachans.h"

struct SPRBUFENTRY { int cb; unsigned pvSpr; };
struct SPRBUF { unsigned pdmatag; unsigned pvSpr; SPRBUFENTRY aentry[8]; int centry; int sprbs; };
extern "C" SPRBUF B_003DD2C0[2];
extern "C" int g_2c3c5c;
extern "C" void func_002417F0(DMACHANNEL *, int, int);
extern "C" void func_00241728(DMACHANNEL *, unsigned);

extern "C" void LoadSprBuf__Fie(int cb, ...)
{
    SPRBUF *psprbuf = &B_003DD2C0[1 - g_2c3c5c];
    int centry = 0;
    unsigned ipvSpr = psprbuf->pvSpr;
    if (psprbuf->sprbs == 3)
        func_002417F0(g_2de59c, 0, 0);
    psprbuf->sprbs = 1;
    char *argp = (char *)__builtin_next_arg(cb) - 48;
    unsigned pvSource = *(unsigned *)(argp - 8);
    while (cb != 0) {
        cb = (cb + 0xF) & ~0xF;
        argp += 8;
        int cbNext = *(int *)(argp - 8);
        ipvSpr = ipvSpr + 0x10;
        psprbuf->aentry[centry].pvSpr = ipvSpr;
        psprbuf->aentry[centry].cb = cb;
        ipvSpr = ipvSpr + cb;
        argp += 8;
        unsigned pvSourceNext = *(unsigned *)(argp - 8);
        if (pvSource != 0) {
            u64 tag = (u64)(cb >> 4) | ((u64)DMA_ADDRESS(pvSource) << 32);
            u64 *ptag = (u64 *)(psprbuf->pdmatag + centry * 16);
            if (pvSourceNext != 0)
                *ptag = tag | 0x30000000UL;
            else
                *ptag = tag;
        }
        centry = centry + 1;
        pvSource = pvSourceNext;
        cb = cbNext;
    }
    psprbuf->centry = centry;
    DMACHANNEL *channel = g_2de5a0;
    channel->control = channel->control | 0x40;
    channel->scratchAddress = (psprbuf->pvSpr & 0x0FFFFFFF) | 0x80000000;
    func_00241728(channel, psprbuf->pdmatag & 0x0FFFFFFF);
}
