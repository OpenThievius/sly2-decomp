// SPDX-License-Identifier: GPL-3.0-or-later
#include "vifs.h"
extern "C" {
extern VIFS g_2dea28;
static inline void Skip(VIFS *pv, int n) { pv->pbCur = pv->pbCur + n; }
static inline void Pad(VIFS *pv) { while ((int)pv->pbCur & 0xF) { *(int *)pv->pbCur = 0; pv->pbCur = pv->pbCur + 4; } }
static inline void Tail(VIFS *pv, char *tail)
{
    *(int *)pv->pbCur = 0x6C03C004;
    int *to = (int *)(pv->pbCur += 4);
    int *from = (int *)tail;
    int n = 8;
    do {
        n -= 4;
        int w0 = from[0]; int w1 = from[1]; int w2 = from[2]; int w3 = from[3];
        from += 4;
        to[0] = w0; to[1] = w1; to[2] = w2; to[3] = w3;
        to += 4;
    } while (n >= 0);
    pv->pbCur = pv->pbCur + 0x30;
}
static inline void Full(VIFS *pv, char *src, int *flagp)
{
    *(int *)(pv->pbCur) = 0x6C04C000;
    int *from = (int *)src;
    *flagp &= 2;
    int *to = (int *)(pv->pbCur += 4);
    int n = 0xC;
    do {
        n -= 4;
        int w0 = from[0]; int w1 = from[1]; int w2 = from[2]; int w3 = from[3];
        from += 4;
        to[0] = w0; to[1] = w1; to[2] = w2; to[3] = w3;
        to += 4;
    } while (n >= 0);
    pv->pbCur = pv->pbCur + 0x40;
}
static inline void Half(VIFS *pv, char *src, int *flagp)
{
    *(int *)(pv->pbCur) = 0x6C01C002;
    int *from = (int *)(src + 0x20);
    *flagp &= 2;
    int *to = (int *)(pv->pbCur += 4);
    int n = 0;
    do {
        n -= 4;
        int w0 = from[0]; int w1 = from[1]; int w2 = from[2]; int w3 = from[3];
        from += 4;
        to[0] = w0; to[1] = w1; to[2] = w2; to[3] = w3;
        to += 4;
    } while (n >= 0);
    pv->pbCur = pv->pbCur + 0x10;
}
void EmitGlyphDma(char *self, char *src, char *tail, int flags)
{
    u8 *tag = g_2dea28.pbCur;
    *(long *)tag = 0x10000000;
    g_2dea28.pbCur = g_2dea28.pbCur + 0x10;
    if (flags & 1) {
        Full(&g_2dea28, src, &flags);
    } else {
        Half(&g_2dea28, src, &flags);
    }
    *(int *)(tail + 0xC) = 0x7FFF;
    if (*(unsigned short *)(self + 0x12) < 2U)
        *(int *)(tail + 4) = 0;
    else
        *(int *)(tail + 4) = 1;
    if (flags != 0 || *(int *)(tail + 4) != 0) {
        Tail(&g_2dea28, tail);
    }
    Pad(&g_2dea28);
    *(int *)tag |= (int)((g_2dea28.pbCur - tag) >> 4) - 1;
    Pad(&g_2dea28);
    *(long *)g_2dea28.pbCur = ((long)*(int *)(self + 0x1C) << 32) | 0x50000000;
    Skip(&g_2dea28, 0x10);
}
}
