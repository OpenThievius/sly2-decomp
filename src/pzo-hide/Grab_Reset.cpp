// SPDX-License-Identifier: GPL-3.0-or-later
#include "pzo_hide.h"

struct SOHIT;
extern "C" void SoHit_ResetState(SOHIT *pso);
extern "C" void Grab_SetState(struct GRAB *grab, s32 state);
extern "C" void TriggerRsmg(void *, int, RSMG *, void *, int);
extern SW g_sw;

extern "C" void Grab_Reset(GRAB *grab) {
    SoHit_ResetState(grab);
    Grab_SetState(grab, 0);
    TriggerRsmg(&g_sw, grab->crsmg, grab->arsmg, grab, 0);
}
