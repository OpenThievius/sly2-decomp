// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
#include "ee.h"
#include "blot.h"
#include "vifpacket.h"
#include "screen.h"
#include "fbsprite.h"
#include "shapecharacter.h"
#include "drawentry.h"
extern "C" {
extern VIFS g_2dea28;
DRAWENTRY *AddDrawEntry(void);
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
    AddVifTag(&g_2dea28, DMA_TAG_CNT);
    AddVifUnpackWords(&g_2dea28, VIF_UNPACK_V4_32(4, 0xC000), (int *)&mat, 16);
    AddVifUnpackWords(&g_2dea28, VIF_UNPACK_V4_32(3, 0xC004), (int *)pparam, 12);
    PadVif(&g_2dea28);
    *(int *)tag |= (int)((g_2dea28.pbCur - tag) >> 4) - 1;
    *(s64 *)g_2dea28.pbCur = DMA_TAG_RET;
    g_2dea28.pbCur += 0x10;
    DRAWENTRY *pentry = AddDrawEntry();
    pentry->kind = 0x15;
    pentry->zSort = pparam->base + (float)(pcharacter->pblot->order << 0x12);
    pentry->pqwPacket = (u32 *)EE_PHYSICAL((sptr)tag);
    pentry->nExtra = pcharacter->call;
}
}
