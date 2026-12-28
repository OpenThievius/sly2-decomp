/* SPDX-License-Identifier: GPL-3.0-or-later */
#include "sly2.h"
#include "po.h"
#include "sw.h"
extern "C" SW g_sw;
extern "C" void *__builtin_new(unsigned int);
extern "C" int GetPoVjoyMode(PO *);
extern "C" void *VJOY_constructor(void *, PO *);
struct JOY;
extern "C" void SetVjoyMode(struct JOY *pjoy, s32 vjoym);
extern "C" void SetSwFocusBase(SW *, PO *);
extern "C" void SetPoPlayable(PO *ppo, int vjoym)
{
    if (vjoym == GetPoVjoyMode(ppo))
        return;
    if (ppo->pjoy == 0) {
        unsigned cpo = g_sw.clo;
        if (cpo >= 16)
            return;
        g_sw.aplo[cpo] = ppo;
        g_sw.clo = cpo + 1;
        ppo->pjoy = (JOY *)VJOY_constructor(__builtin_new(0xE0), ppo);
    }
    if (vjoym >= -1) {
        if (vjoym > 0) {
            if (vjoym == 1 && ppo != g_sw.ppoFocusBase) {
                PO *ppoFocus = g_sw.ppoFocusBase;
                if (ppoFocus != 0)
                    ppoFocus->SetPlayable(0);
                SetSwFocusBase(&g_sw, ppo);
            }
        } else {
            if (ppo == g_sw.ppoFocusBase)
                SetSwFocusBase(&g_sw, 0);
        }
    }
    SetVjoyMode(ppo->pjoy, vjoym);
}
