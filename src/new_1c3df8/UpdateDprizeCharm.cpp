// SPDX-License-Identifier: GPL-3.0-or-later
#include "dprize.h"
#include "clock.h"

extern "C" {
void UpdateDprize(DPRIZE *, float dt);

// UpdateDprizeCharm: the base update; an idle charm expires when its wait runs out
void UpdateDprizeCharm(DPRIZECHARM *pcharm, float dt)
{
    UpdateDprize(pcharm, dt);
    if (pcharm->dprizes == DPRIZES_IDLE) {
        pcharm->wait -= g_2dded0.dt;
        if (pcharm->wait <= 0.0f)
            pcharm->SetDprizes(DPRIZES_EXPIRING);
    }
}
}
