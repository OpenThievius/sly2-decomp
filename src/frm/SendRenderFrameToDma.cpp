// SPDX-License-Identifier: GPL-3.0-or-later
#include "frm.h"
#include "dmachans.h"

extern "C" {
void BuildAllDrawEnvGifs();
void FlushSaaUnpacks();
void SendGsPacketAndWait(DMACHANNEL *, QW *);

// Sends the frame's VIF packet and, when asked, its GIF packet.
void SendRenderFrameToDma(FRM *frame, int sendGif) {
    FlushSaaUnpacks();
    BuildAllDrawEnvGifs();
    SendGsPacketAndWait(g_2de594, frame->pqwVifSend);
    if (sendGif != 0) {
        SendGsPacketAndWait(g_2de598, frame->pqwGif);
    }
}
}
