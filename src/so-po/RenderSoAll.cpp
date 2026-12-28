// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
#include "lo.h"
#include "so.h"
#include "ro.h"
extern "C" void BuildObjectLightPacket(void *, void *, void *);
extern "C" void RenderGlobset(void *, void *, float, float, void *);
extern "C" char g_sw;

extern "C" void RenderSoAll(SO *pso, void *pcm, void *pro, float uAlpha, float uAlphaOther)
{
    struct { RO ro; char extra[0x10]; } copy;
    if (pro == 0 && pso->field_0x134 != 0) {
        copy.ro = *pso->field_0x134;
        pro = &copy.ro;
        BuildObjectLightPacket(&g_sw, pcm, &copy.ro);
    }
    RenderGlobset(&pso->globset, pcm, uAlpha, uAlphaOther, pro);
    for (LO *pchild = (LO *)pso->dlChild.head; pchild != pso->ploChildEnd; pchild = pchild->ploNext)
        pchild->Slot20(pcm, uAlpha, uAlphaOther, (RO *)pro);
}
