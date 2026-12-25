// SPDX-License-Identifier: GPL-3.0-or-later
#include "frm.h"
#include "dmachans.h"

extern "C" {
void BuildAllDrawEnvGifs();
void FlushSaaUnpacks();
void SendDmaSyncGsFinish__FP10sceDmaChanP2QW(DMACHANNEL *, QW *);

// Sends the frame's VIF packet and, when asked, its GIF packet.
void RenderFrame__FP3FRMi(FRM *frame, int sendGif) {
    FlushSaaUnpacks();
    BuildAllDrawEnvGifs();
    SendDmaSyncGsFinish__FP10sceDmaChanP2QW(g_2de594, frame->pqwVifSend);
    if (sendGif != 0) {
        SendDmaSyncGsFinish__FP10sceDmaChanP2QW(g_2de598, frame->pqwGif);
    }
}
}
