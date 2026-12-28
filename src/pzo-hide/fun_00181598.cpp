// SPDX-License-Identifier: GPL-3.0-or-later
#include "pzo_hide.h"

struct SOHIT;
extern "C" void SoHit_ResetState(SOHIT *pso);
extern "C" void func_001815E8(struct GRAB *grab, s32 state);
extern "C" void TriggerRsmg(void *, int, RSMG *, void *, int);
extern SW g_sw;

extern "C" void func_00181598(GRAB *grab) {
    SoHit_ResetState(grab);
    func_001815E8(grab, 0);
    TriggerRsmg(&g_sw, grab->crsmg, grab->arsmg, grab, 0);
}
