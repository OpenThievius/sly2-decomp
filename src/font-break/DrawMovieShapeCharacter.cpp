// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
#include "ee.h"
#include "blot.h"
#include "vifs.h"
#include "screen.h"
#include "fbsprite.h"
#include "shapecharacter.h"
#include "drawentry.h"
extern "C" {
extern VIFS g_2dea28;
DRAWENTRY *AddDrawEntry(void);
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
void DrawMovieShapeCharacter(SHAPECHARACTER *pcharacter, AFFINE2D *pmatrix, SHAPEPARAM *pparam, int fFade)
{
    MATRIX4 mat;
    memset(&mat, 0, sizeof(mat));
    mat.mat[0][0] = pmatrix->a * 0.8f;
    mat.mat[0][1] = pmatrix->b * GS_LINES_PER_UNIT;
    mat.mat[1][0] = pmatrix->c * 0.8f;
    mat.mat[1][1] = pmatrix->d * GS_LINES_PER_UNIT;
    mat.mat[2][0] = pmatrix->e * 0.8f + pcharacter->pblot->pblotSelf->field_0x9C + 786432.0f;
    mat.mat[2][1] = pmatrix->f * GS_LINES_PER_UNIT + pcharacter->pblot->pblotSelf->field_0xA0 + 786432.0f;
    mat.mat[2][2] = 1.0f;
    mat.mat[3][3] = 1.0f;
    if (pcharacter->count >= 2U)
        pparam->kind = 1;
    else
        pparam->kind = 0;
    pparam->limit = 0x7FFF;
    if (fFade) {
        float cutoff = pparam->cutoff;
        pparam->cutoff = 1.0f;
        if (cutoff < 1.0f) {
            int limit = pcharacter->limit;
            int scaled = (int)((float)limit * cutoff);
            if (scaled < limit) limit = scaled;
            int value = limit > 2 ? limit : 3;
            pparam->limit = value;
            if ((unsigned)value > 0x7FFF) pparam->limit = 0x7FFF;
        }
    }
    u8 *tag = g_2dea28.pbCur;
    AddTag(&g_2dea28, 0x10000000);
    AddUnpack(&g_2dea28, 0x6C04C000, (int *)&mat, 16);
    AddUnpack(&g_2dea28, 0x6C03C004, (int *)pparam, 12);
    Pad(&g_2dea28);
    *(int *)tag |= (int)((g_2dea28.pbCur - tag) >> 4) - 1;
    *(s64 *)g_2dea28.pbCur = 0x60000000;
    g_2dea28.pbCur += 0x10;
    DRAWENTRY *slot = AddDrawEntry();
    slot->kind = 0x15;
    slot->zSort = pparam->base + (float)(pcharacter->pblot->order << 0x12);
    slot->pqwPacket = (u32 *)(EE_PHYSICAL((sptr)tag));
    slot->nExtra = pcharacter->call;
}
}
