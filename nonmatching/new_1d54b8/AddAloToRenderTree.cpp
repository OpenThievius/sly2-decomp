// SPDX-License-Identifier: GPL-3.0-or-later
#include "types.h"
#include "sly2.h"
#include "lo.h"
#include "so.h"
#include "sw.h"
#include "xf.h"
#include "grfentry.h"
#include "vu0inline.h"
#include "ps2inline.h"

struct RTB;
struct RTEBITS {
    u64 low : 32;
    s64 kind : 4;
    s64 grf : 8;
    u64 flag : 1;
    u64 rest : 19;
};
struct RTE {
    float x, y, z, radius;
    RTEBITS bits;
    RTB *child;
    s32 unknown_0x1C;
};

/* the render tree entry word (0x144) and the world generation (0x140) of an object that is entered in the render tree */
struct SORENDER {
    u8 unknown_0x0[0x144];
    RTE *prte;
};

extern "C" SW B_003DD490;
extern "C" float GMaxAxisScale(MATRIX4 *pmat);
extern "C" RTE *AddSphereToRenderTree(SW *psw, QW pos, int grf, float radius, float sRadius);

/* enters an object's bounding sphere (globset center and radius, moved by its world matrix) in the render tree */
extern "C" void AddAloToRenderTree(SO *pso)
{
    MATRIX4 *pmatWorld = pso->PmatWorld();
    MATRIX4 mat;
    QW row0 = pmatWorld->row[0];
    QW center = *(QW *)pso->globset.center;
    mat.row[0] = row0;
    QW row1 = pmatWorld->row[1];
    mat.row[1] = row1;
    QW row2 = pmatWorld->row[2];
    mat.row[2] = row2;
    QW row3 = pmatWorld->row[3];
    QW posCenter = TransformPoint(center, row0, row1, row2, row3);
    mat.row[3] = row3;
    float scale = GMaxAxisScale(&mat);
    RTE *prte = AddSphereToRenderTree(&B_003DD490, posCenter, ((u8 *)pso)[0x2D], scale * pso->globset.radius, pso->field_0x38);
    ((SORENDER *)pso)->prte = prte;
    if (prte != 0) {
        prte->bits.kind = 4;
        ((SORENDER *)pso)->prte->child = (RTB *)pso;
        GRFENTRY *pgrfentry = pso->pgrfentry;
        if (((sptr)pgrfentry ^ 1) & 1)
            pgrfentry->grf = pgrfentry->grf | 0x80;
        else
            pso->grfSw = (u32)pgrfentry | 0x80;
        pso->field_0x140 = pso->pxfRoot->generation;
    }
}
