// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
#include "lo.h"
#include "so.h"
#include "ro.h"
extern "C" void func_001A4478(void *, void *, void *);
extern "C" void RenderGlobset(void *, void *, float, float, void *);
extern "C" char B_003DD490;

extern "C" void func_001F3CC8(SO *pso, void *pcm, void *pro, float uAlpha, float uAlphaOther)
{
    struct { RO ro; char extra[0x10]; } copy;
    if (pro == 0 && pso->field_0x134 != 0) {
        copy.ro = *pso->field_0x134;
        pro = &copy.ro;
        func_001A4478(&B_003DD490, pcm, &copy.ro);
    }
    RenderGlobset(&pso->globset, pcm, uAlpha, uAlphaOther, pro);
    for (LO *pchild = (LO *)pso->dlChild.head; pchild != pso->ploChildEnd; pchild = pchild->ploNext)
        pchild->Slot20(pcm, uAlpha, uAlphaOther, (RO *)pro);
}
