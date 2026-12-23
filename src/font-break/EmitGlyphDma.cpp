// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
#include "vifs.h"
/* a shape character of a movie: DrawMovieCharacter's kind 1 */
struct SHAPECHARACTER { u8 unknown_0x0[0x8]; struct BLOT *pblot; u8 unknown_0xC[0x6]; u16 count; s32 limit; u8 unknown_0x18[0x4]; s32 call; };
struct SHAPEPARAM { s32 field_0x0; s32 kind; f32 base; s32 limit; u8 unknown_0x10[0x1C]; f32 cutoff; };
extern "C" {
extern VIFS g_2dea28;
static inline void Pad(VIFS *pv) { while ((sptr)pv->pbCur & 0xF) { *(int *)pv->pbCur = 0; pv->pbCur = pv->pbCur + 4; } }
/* the word copy of VIFS::AddVifUnpack: the remainder first, then four words a step */
static inline void CopyWords(int *to, int *from, int count)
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
static inline void AddUnpack(VIFS *pv, int code, int *from, int count)
{
    *(int *)pv->pbCur = code;
    pv->pbCur += 4;
    CopyWords((int *)pv->pbCur, from, count);
    pv->pbCur += count * 4;
}
static inline void AddTag(VIFS *pv, s64 tag) { *(s64 *)pv->pbCur = tag; pv->pbCur += 0x10; }
void EmitGlyphDma(SHAPECHARACTER *pcharacter, MATRIX4 *pmatrix, SHAPEPARAM *pparam, int grf)
{
    u8 *tag = g_2dea28.pbCur;
    AddTag(&g_2dea28, 0x10000000);
    if (grf & 1) {
        AddUnpack(&g_2dea28, 0x6C04C000, (int *)pmatrix, 16);
    } else {
        AddUnpack(&g_2dea28, 0x6C01C002, (int *)&pmatrix->mat[2], 4);
    }
    pparam->limit = 0x7FFF;
    if (pcharacter->count >= 2U)
        pparam->kind = 1;
    else
        pparam->kind = 0;
    if ((grf & 2) || pparam->kind)
        AddUnpack(&g_2dea28, 0x6C03C004, (int *)pparam, 12);
    Pad(&g_2dea28);
    *(int *)tag |= (int)((g_2dea28.pbCur - tag) >> 4) - 1;
    Pad(&g_2dea28);
    AddTag(&g_2dea28, ((s64)pcharacter->call << 32) | 0x50000000);
}
}
