// SPDX-License-Identifier: GPL-3.0-or-later
#include "types.h"
#include "cmpeg.h"
#include "dmachans.h"
#include "clock.h"
#include "lm.h"

/* the movie's subtitle as this thread reads it: the range of time since tPicture in which it shows */
struct SUBTITLE { u8 unknown_0x0[0x8]; LM lmShown; };

extern "C" int WaitSema(int);
extern "C" void SendGsPacketAndWait(DMACHANNEL *, void *);
extern "C" void RestoreGsBuffers__Fv();
extern "C" void SwapGsBuffers__Fv();
extern "C" int FCheckLm__FP2LMf(LM *, float);
extern "C" CMpeg B_002F66B0;
extern "C" CLOCK g_2dded0;
/* the packets in the movie's buffer, as DrawMpegFrame and UploadMovieFrame build them */
#define MOVIE_BUFFER_UPLOAD_PACKET 0x3F8E80
#define MOVIE_BUFFER_DRAW_PACKET 0x41BC00
#define MOVIE_BUFFER_SUBTITLE_PACKET 0x41DC00
#ifdef VERSION_EU
/* the 30 fps movie on the 50 Hz display: every third frame is shown for one field, the others for two */
#define CFRAME_PER_SINGLE 3
#endif

/* The movie's display thread: for each decoded picture it uploads it, draws it with its subtitle and shows it for the fields it lasts. */
extern "C" void MpegDisplayThread()
{
#ifdef VERSION_EU
    int cframe = 0;
#endif
    for (;;) {
        B_002F66B0.SetPending(0);
        WaitSema(B_002F66B0.sema);
        void *ppacketSubtitle = 0;
        B_002F66B0.SetPending(1);
        SendGsPacketAndWait(g_2de598, B_002F66B0.PbPacket(MOVIE_BUFFER_UPLOAD_PACKET));
        B_002F66B0.SetPending(2);
        RestoreGsBuffers__Fv();
        if (B_002F66B0.psubtitle != 0) {
            if (FCheckLm__FP2LMf(&B_002F66B0.psubtitle->lmShown, g_2dded0.tReal - B_002F66B0.tPicture))
                ppacketSubtitle = B_002F66B0.PbPacket(MOVIE_BUFFER_SUBTITLE_PACKET);
        }
        SendGsPacketAndWait(g_2de598, B_002F66B0.pbBuffer + MOVIE_BUFFER_DRAW_PACKET);
        if (ppacketSubtitle != 0)
            SendGsPacketAndWait(g_2de598, ppacketSubtitle);
        SwapGsBuffers__Fv();
#ifdef VERSION_EU
        if (++cframe % CFRAME_PER_SINGLE != 0)
#endif
        {
            SendGsPacketAndWait(g_2de598, B_002F66B0.pbBuffer + MOVIE_BUFFER_DRAW_PACKET);
            if (ppacketSubtitle != 0)
                SendGsPacketAndWait(g_2de598, ppacketSubtitle);
            SwapGsBuffers__Fv();
        }
    }
}
