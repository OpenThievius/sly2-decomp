#include "sly2.h"
#include "frm.h"
#include "cm.h"
#include "new_1c0920_api.h"
struct DMAS;

#define FRAME_COUNT 2
#define FRAME_GRF_BLEND_PREVIOUS 1 // FRM::grf
#define BUFFER_MODE_FRAMES 3       // SetFrameBufferMode: memory for the two frames' packets
#define DRAW_ENVIRONMENT_QUADWORDS 12

extern int g_bufmode;      // the buffer mode, 0 for none
extern int g_2deb1c;        // the semaphore that counts frames free to build
extern unsigned g_ifrmBuild; // the next frame to build
extern FRM g_afrm[FRAME_COUNT];
extern FRM *g_2dea4c;       // the frame being built
extern DMAS g_gifsFrame;   // its GIF stream
extern DMAS g_2dea28;     // its VIF stream
extern char g_aqwDrawEnvGifs[];   // the packet that sets the drawing environment (BuildAllDrawEnvGifs)
extern "C" void WaitSema(int);
void ClearPendingFrame(FRM *);
extern "C" void AllocStatic__4DMASiP2QW(DMAS *dmas, s32 quadwordCount, QW *memory);
extern "C" void AddDmaRefs__4DMASiP2QW(DMAS *dmas, int quadwordCount, QW *data);
extern "C" void AddDmaCnt__4DMAS(DMAS *dmas);

// Starts the next frame: waits until the render thread is done with it, empties it and points the two streams at its buffers.
void OpenFrame__Fv()
{
    if (g_bufmode == 0) SetFrameBufferMode(BUFFER_MODE_FRAMES);
    WaitSema(g_2deb1c);
    unsigned index = g_ifrmBuild;
    g_ifrmBuild = index + 1;
    g_2dea4c = &g_afrm[index];
    if (g_ifrmBuild >= FRAME_COUNT) g_ifrmBuild = 0;
    ClearPendingFrame(g_2dea4c);
    FRM *frame = g_2dea4c;
    frame->field_0x4C = g_cm.field_0x14;
    frame->grf = FRAME_GRF_BLEND_PREVIOUS;
    frame->grfFontLoaded = 0;
    frame->pqwVifSend = 0;
    AllocStatic__4DMASiP2QW(&g_gifsFrame, frame->cqwGifBuffer, frame->pqwGifBuffer);
    AllocStatic__4DMASiP2QW(&g_2dea28, g_2dea4c->cqwVifBuffer, g_2dea4c->pqwVifBuffer);
    AddDmaRefs__4DMASiP2QW(&g_gifsFrame, DRAW_ENVIRONMENT_QUADWORDS, (QW *)g_aqwDrawEnvGifs);
    AddDmaCnt__4DMAS(&g_gifsFrame);
}
