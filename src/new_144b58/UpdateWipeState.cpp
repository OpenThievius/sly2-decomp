// SPDX-License-Identifier: GPL-3.0-or-later
#include "wipe.h"

extern "C" {
s32 FAsegaGone(ASEGA *asega);
int FStreamPlaying(u8 *pstreams, int hstream);
void ReleaseAsegaHandle(ASEGA **ppasega);
extern u8 g_sndsystem[];

void UpdateWipeState(WIPE *pwipe) {
    switch (pwipe->wipes) {
    case 0:
        SetWipeState(pwipe, 1);
        return;
    case 3:
        if (FStreamPlaying(g_sndsystem, pwipe->hstream) == 0) {
            SetWipeState(pwipe, 2);
            return;
        }
        return;
    case 2:
        ASEGA *pasega = pwipe->pasega;
        if ((pasega == 0) || (FAsegaGone(pasega) != 0)) {
            ReleaseAsegaHandle(&pwipe->pasega);
            SetWipeState(pwipe, -1);
        }
        break;
    }
}
}
