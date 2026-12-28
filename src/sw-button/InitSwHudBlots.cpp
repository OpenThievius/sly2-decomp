// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
#include "sw.h"
struct BLOT;
#define HUDBLOT_COUNT 4

extern SW g_sw;
extern "C" int D_002C3E70[];
extern "C" LO *PloFindSwObject_thunk(SW *psw, int grffso, int oid, LO *ploContext);
extern "C" void SetBlotTransform(BLOT *blot, s128 *source);
extern "C" int CcluesFound();
extern "C" int func_001C7D00();
extern "C" void InitSwHudBlots(SW *psw)
{
    float transform[8];
    memset(transform, 0, sizeof(transform));
    transform[3] = 1.0f;
    transform[0] = 1.0f;
    for (int iblot = 0; iblot < HUDBLOT_COUNT; iblot++) {
        LO *pblot = PloFindSwObject_thunk(&g_sw, 0x405, D_002C3E70[iblot], 0);
        if (pblot) {
            SetBlotTransform((BLOT *)pblot, (s128 *)transform);
            psw->ahudblot[iblot].plo = pblot;
        }
    }
    psw->cclueFound = CcluesFound();
    psw->cclueMax = func_001C7D00();
}
