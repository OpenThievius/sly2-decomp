// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
#include "screen.h"
#include "recon.h"

extern "C" void InitBinocRecon(BINOCRECON *pbinocrecon, BINOC *pbinoc)
{
    VECTOR *pposCenter = (VECTOR *)&pbinocrecon->posCenter;
    pposCenter->x = 0.0f;
    pbinocrecon->pbinoc = pbinoc;
    pposCenter->y = 0.0f;
    pposCenter->z = 0.0f;
    float x = pposCenter->x;
    float y = pposCenter->y;
    pposCenter->x = x * 320.0f + 320.0f;
    pposCenter->y = SCREEN_CENTER_Y;
    pposCenter->z = y;
    pbinocrecon->state = -1;
}
