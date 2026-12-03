#include "sly2.h"
#include "frm.h"
#include "dmachans.h"
extern FRM B_002DEA50[2];
extern unsigned B_002DEB0C;
extern FRM *g_2deb14;
extern int g_2deb18;
extern int g_2deb1c;
extern int g_2deb20;
extern int g_2dedbc;
extern "C" int WaitSema(int);
extern "C" void SignalSema(int);
extern "C" void FlushSaaUnpacks(void);
extern "C" void RestoreGsBuffers__Fv(void);
extern "C" void BuildAllDrawEnvGifs(void);
extern "C" void SendDmaSyncGsFinish__FP10sceDmaChanP2QW(DMACHANNEL *, void *);
extern "C" void BlendPrevFrame__Fv(void);
extern "C" void func_002417F0(DMACHANNEL *, int, int);
extern "C" void SwapGsBuffers__Fv(void);
static inline void SendDmaSync_160B70(DMACHANNEL *chan, void *pqw)
{
    SendDmaSyncGsFinish__FP10sceDmaChanP2QW(chan, pqw);
}
extern "C" void FrameRenderLoop__FPv(void *pv)
{
    for (;;) {
        g_2deb20 = 1;
        WaitSema(g_2deb18);
        g_2deb14 = &B_002DEA50[B_002DEB0C];
        g_2deb20 = 0;
        B_002DEB0C = B_002DEB0C + 1;
        if (B_002DEB0C > 1)
            B_002DEB0C = 0;
        FlushSaaUnpacks();
        RestoreGsBuffers__Fv();
        BuildAllDrawEnvGifs();
        SendDmaSync_160B70(g_2de594, g_2deb14->pqwVifSend);
        SendDmaSync_160B70(g_2de598, g_2deb14->pqwGif);
        if ((g_2deb14->grf & 1) != 0)
            BlendPrevFrame__Fv();
        func_002417F0(g_2de594, 0, 0);
        SignalSema(g_2deb1c);
        SwapGsBuffers__Fv();
        g_2dedbc = 1;
    }
}
