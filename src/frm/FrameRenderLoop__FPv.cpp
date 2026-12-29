#include "sly2.h"
#include "frm.h"
#include "dmachans.h"

#define FRAME_COUNT 2
#define FRAME_GRF_BLEND_PREVIOUS 1 // FRM::grf

extern FRM g_afrm[FRAME_COUNT];
extern unsigned g_ifrmRender; // the next frame to render
extern FRM *g_2deb14;       // the frame being rendered, or the last one
extern int g_2deb18;        // the semaphore that counts frames ready to render
extern int g_2deb1c;        // the semaphore that counts frames free to build
extern int g_2deb20;        // the thread is waiting for a frame
extern int g_2dedbc;
extern "C" int WaitSema(int);
extern "C" void SignalSema(int);
extern "C" void FlushSaaUnpacks(void);
void RestoreGsBuffers(void);
extern "C" void BuildAllDrawEnvGifs(void);
extern "C" void SendGsPacketAndWait(DMACHANNEL *channel, QW *packet);
extern "C" void BlendPrevFrame__Fv(void);
extern "C" s32 func_002417F0(DMACHANNEL *, int, int);
void SwapGsBuffers(void);
static inline void SendPacket(DMACHANNEL *channel, QW *packet)
{
    SendGsPacketAndWait(channel, packet);
}

// The render thread: sends each frame's two packets when CloseFrame says it is ready, then shows it.
extern "C" void FrameRenderLoop__FPv(void *argument)
{
    for (;;) {
        g_2deb20 = 1;
        WaitSema(g_2deb18);
        g_2deb14 = &g_afrm[g_ifrmRender];
        g_2deb20 = 0;
        g_ifrmRender += 1;
        if (g_ifrmRender >= FRAME_COUNT)
            g_ifrmRender = 0;
        FlushSaaUnpacks();
        RestoreGsBuffers();
        BuildAllDrawEnvGifs();
        SendPacket(g_2de594, g_2deb14->pqwVifSend);
        SendPacket(g_2de598, g_2deb14->pqwGif);
        if ((g_2deb14->grf & FRAME_GRF_BLEND_PREVIOUS) != 0)
            BlendPrevFrame__Fv();
        func_002417F0(g_2de594, 0, 0);
        SignalSema(g_2deb1c);
        SwapGsBuffers();
        g_2dedbc = 1;
    }
}
