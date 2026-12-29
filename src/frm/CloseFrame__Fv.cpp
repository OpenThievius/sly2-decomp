// SPDX-License-Identifier: GPL-3.0-or-later
#include "frm.h"
#include "gifs.h"
#include "vifs.h"
extern "C" {
void FinalizeFrameVifs__FP4VIFSPiPP2QW(VIFS *, int *, QW **);
void CloseDrawBuffer(GIFS *gifs, u32 *quadwordCount, QW **packet);
void ClearDl__FP2DL(DL *);
int SignalSema(int);
extern VIFS g_2dea28;    // the frame's VIF stream
extern GIFS g_gifsFrame;  // the frame's GIF stream
extern DL g_dlBlipgRelease;    // what the frame being built is to let go of: FRM::dlBlipg
extern DL g_dlBlipRelease;    // the same: FRM::dlBlip
extern FRM *g_2dea4c;    // the frame being built
extern int g_2deb18;     // the semaphore that counts frames ready to render
}

#define QUADWORD_BYTES 16

// Ends the frame's packets, gives it the lists to let go of and hands it to the render thread.
void CloseFrame()
{
    FinalizeFrameVifs__FP4VIFSPiPP2QW(&g_2dea28, &g_2dea4c->cqwVif, &g_2dea4c->pqwVif);
    CloseDrawBuffer(&g_gifsFrame, &g_2dea4c->cqwGif, &g_2dea4c->pqwGif);
    FRM *frame = g_2dea4c;
    frame->cqwVifSend = (int)(((sptr)frame->pqwVif + frame->cqwVif * QUADWORD_BYTES - (sptr)frame->pqwVifSend) >> 4);
    frame->dlBlipg = g_dlBlipgRelease;
    ClearDl__FP2DL(&g_dlBlipgRelease);
    g_2dea4c->dlBlip = g_dlBlipRelease;
    ClearDl__FP2DL(&g_dlBlipRelease);
    g_2dea4c = 0;
    SignalSema(g_2deb18);
}
