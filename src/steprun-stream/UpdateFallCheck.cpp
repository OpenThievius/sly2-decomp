// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
#include "clock.h"
#include "stepguard.h"
#include "guard.h"

extern "C" {
int FGuardOffGround(FALLCHECK *pfallcheck);
extern float RO_002C3DF0; // 0.1f, the delay before a fall counts
}

// runs until no state handler changes the state
extern "C" void UpdateFallCheck(FALLCHECK *pfallcheck)
{
    if (pfallcheck->fEnabled == 0) {
        return;
    }
    int fOffGround = FGuardOffGround(pfallcheck);
    int state;
    do {
        state = pfallcheck->state;
        switch (state) {
        case 0:
            if (fOffGround != 0) {
                SetFallCheckState(pfallcheck, 1);
            }
            break;
        case 1:
            if (fOffGround == 0) {
                SetFallCheckState(pfallcheck, 0);
            } else if (g_2dded0.t - pfallcheck->tState > RO_002C3DF0) {
                if (pfallcheck->pguard->FInvulnerable(0x4000) == 0) {
                    SetFallCheckState(pfallcheck, 2);
                }
            }
            break;
        case 2:
            if (fOffGround == 0) {
                SetFallCheckState(pfallcheck, 0);
            }
            break;
        }
    } while (pfallcheck->state != state);
}
