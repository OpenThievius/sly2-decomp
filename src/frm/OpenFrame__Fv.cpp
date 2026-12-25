#include "sly2.h"
#include "frm.h"
#include "cm.h"
struct DMAS;

#define FRAME_COUNT 2
#define FRAME_GRF_BLEND_PREVIOUS 1 // FRM::grf
#define BUFFER_MODE_FRAMES 3       // SetFrameBufferMode: memory for the two frames' packets
#define DRAW_ENVIRONMENT_QUADWORDS 12

extern int B_003D3980;      // the buffer mode, 0 for none
extern int g_2deb1c;        // the semaphore that counts frames free to build
extern unsigned B_002DEB10; // the next frame to build
extern FRM B_002DEA50[FRAME_COUNT];
extern FRM *g_2dea4c;       // the frame being built
extern char B_002DEA00[];   // its GIF stream
extern char g_2dea28[];     // its VIF stream
extern char B_002DF740[];   // the packet that sets the drawing environment (BuildAllDrawEnvGifs)
extern "C" void SetFrameBufferMode(int);
extern "C" void WaitSema(int);
void ClearPendingFrame(FRM *);
void AllocStatic__4DMASiP2QW(void *, int, QW *);
void AddDmaRefs__4DMASiP2QW(void *, int, QW *);
void AddDmaCnt__4DMAS(void *);

// Starts the next frame: waits until the render thread is done with it, empties it and points the two streams at its buffers.
void OpenFrame__Fv()
{
    if (B_003D3980 == 0) SetFrameBufferMode(BUFFER_MODE_FRAMES);
    WaitSema(g_2deb1c);
    unsigned index = B_002DEB10;
    B_002DEB10 = index + 1;
    g_2dea4c = &B_002DEA50[index];
    if (B_002DEB10 >= FRAME_COUNT) B_002DEB10 = 0;
    ClearPendingFrame(g_2dea4c);
    FRM *frame = g_2dea4c;
    frame->field_0x4C = B_002DDF40.field_0x14;
    frame->grf = FRAME_GRF_BLEND_PREVIOUS;
    frame->grfFontLoaded = 0;
    frame->pqwVifSend = 0;
    AllocStatic__4DMASiP2QW(B_002DEA00, frame->cqwGifBuffer, frame->pqwGifBuffer);
    AllocStatic__4DMASiP2QW(g_2dea28, g_2dea4c->cqwVifBuffer, g_2dea4c->pqwVifBuffer);
    AddDmaRefs__4DMASiP2QW(B_002DEA00, DRAW_ENVIRONMENT_QUADWORDS, (QW *)B_002DF740);
    AddDmaCnt__4DMAS(B_002DEA00);
}
