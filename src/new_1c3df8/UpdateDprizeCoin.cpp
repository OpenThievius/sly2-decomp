// SPDX-License-Identifier: GPL-3.0-or-later
#include "dprize.h"
#include "clock.h"

extern "C" {
void UpdateDprize(DPRIZE *, float dt);

// UpdateDprizeCoin: the base update; an idle coin expires when its wait runs out
void UpdateDprizeCoin(DPRIZECOIN *pcoin, float dt)
{
    UpdateDprize(pcoin, dt);
    if (pcoin->dprizes == DPRIZES_IDLE) {
        pcoin->wait -= g_2dded0.dt;
        if (pcoin->wait <= 0.0f)
            pcoin->SetDprizes(DPRIZES_EXPIRING);
    }
}
}
