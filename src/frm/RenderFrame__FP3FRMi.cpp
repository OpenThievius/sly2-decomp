// SPDX-License-Identifier: GPL-3.0-or-later
#include "frm.h"
#include "dmachans.h"

extern "C" {
void BuildAllDrawEnvGifs();
void FlushSaaUnpacks();
void SendDmaSyncGsFinish__FP10sceDmaChanP2QW(DMACHANNEL *, QW *);

void RenderFrame__FP3FRMi(FRM *frm, int fSendGif) {
    FlushSaaUnpacks();
    BuildAllDrawEnvGifs();
    SendDmaSyncGsFinish__FP10sceDmaChanP2QW(g_2de594, frm->pqwVifSend);
    if (fSendGif != 0) {
        SendDmaSyncGsFinish__FP10sceDmaChanP2QW(g_2de598, frm->pqwGif);
    }
}
}
