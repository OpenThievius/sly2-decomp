// SPDX-License-Identifier: GPL-3.0-or-later
#include "frm.h"
#include "gifs.h"
#include "vifs.h"
extern "C" {
void FinalizeFrameVifs__FP4VIFSPiPP2QW(VIFS *, int *, QW **);
void FinalizeFrameGifs__FP4GIFSPiPP2QW(GIFS *, int *, QW **);
void ClearDl__FP2DL(DL *);
int SignalSema(int);
extern VIFS g_2dea28;    // the frame's VIF stream
extern GIFS B_002DEA00;  // the frame's GIF stream
extern DL B_002DEAF0;    // what the frame being built is to let go of: FRM::dlBlipg
extern DL B_002DEB00;    // the same: FRM::dlBlip
extern FRM *g_2dea4c;    // the frame being built
extern int g_2deb18;     // the semaphore that counts frames ready to render
}

#define QUADWORD_BYTES 16

// Ends the frame's packets, gives it the lists to let go of and hands it to the render thread.
void CloseFrame()
{
    FinalizeFrameVifs__FP4VIFSPiPP2QW(&g_2dea28, &g_2dea4c->cqwVif, &g_2dea4c->pqwVif);
    FinalizeFrameGifs__FP4GIFSPiPP2QW(&B_002DEA00, &g_2dea4c->cqwGif, &g_2dea4c->pqwGif);
    FRM *frame = g_2dea4c;
    frame->cqwVifSend = (int)(((sptr)frame->pqwVif + frame->cqwVif * QUADWORD_BYTES - (sptr)frame->pqwVifSend) >> 4);
    frame->dlBlipg = B_002DEAF0;
    ClearDl__FP2DL(&B_002DEAF0);
    g_2dea4c->dlBlip = B_002DEB00;
    ClearDl__FP2DL(&B_002DEB00);
    g_2dea4c = 0;
    SignalSema(g_2deb18);
}
