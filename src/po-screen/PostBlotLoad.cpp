// SPDX-License-Identifier: GPL-3.0-or-later
#include "sw.h"
#include "blot.h"
#include "screen.h"

struct LO;
extern "C" void PostLoLoad(LO *plo);
struct LO;
extern "C" LO *PloFindSwObject_thunk(SW *psw, int grffso, int oid, LO *ploContext);
extern "C" void SetAloFreezeMode(LO *plo, int freezeMode);
extern "C" SW g_sw;

extern "C" void PostBlotLoad(BLOT *blot) {
    PostLoLoad(blot);
    if (blot->field_0xBC != 0 && g_sw.pfont == 0)
        g_sw.pfont = PloFindSwObject_thunk(&g_sw, 0x405, 0x374, blot);
    int height = blot->height;
    blot->pblotSelf = blot;
    blot->field_0xA8 = BLOT_MODAL_NONE;
    int heightScaled = (height << 9) / 0x280;
    float widthScaled = (float)blot->width * GS_LINES_PER_UNIT;
    blot->field_0xA0 = 2048.0f - widthScaled * 0.5f;
    blot->field_0x9C = 2048.0f - (float)heightScaled * 0.5f;
    if (blot->field_0x6D != 0) {
        blot->Select(-1);
    }
    SetAloFreezeMode(blot, 1);
    if (!(blot->grfSw & 1))
        blot->pgrfentry->grf |= 0x102;
    else
        blot->grfSw |= 0x102;
}
