// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
#include "vifpacket.h"
#include "shapecharacter.h"
extern "C" {
extern VIFS g_2dea28;
void EmitGlyphDma(SHAPECHARACTER *pcharacter, MATRIX4 *pmatrix, SHAPEPARAM *pparam, int grfSend)
{
    u8 *tag = g_2dea28.pbCur;
    AddVifTag(&g_2dea28, DMA_TAG_CNT);
    if (grfSend & GLYPH_SEND_MATRIX) {
        AddVifUnpackWords(&g_2dea28, VIF_UNPACK_V4_32(4, 0xC000), (int *)pmatrix, 16);
    } else {
        AddVifUnpackWords(&g_2dea28, VIF_UNPACK_V4_32(1, 0xC002), (int *)&pmatrix->mat[2], 4);
    }
    pparam->limit = 0x7FFF;
    if (pcharacter->count >= 2U)
        pparam->kind = 1;
    else
        pparam->kind = 0;
    if ((grfSend & GLYPH_SEND_PARAM) || pparam->kind)
        AddVifUnpackWords(&g_2dea28, VIF_UNPACK_V4_32(3, 0xC004), (int *)pparam, 12);
    PadVif(&g_2dea28);
    *(int *)tag |= (int)((g_2dea28.pbCur - tag) >> 4) - 1;
    PadVif(&g_2dea28);
    AddVifTag(&g_2dea28, ((s64)pcharacter->call << 32) | VIF_CODE_DIRECT);
}
}
