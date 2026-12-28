#include "frm.h"
#include "new_1c0920_api.h"

#define FRAME_COUNT 2
#define REDRAW_COUNT 3
#define FRAME_GRF_BLEND_PREVIOUS 1 // FRM::grf
#define BUFFER_MODE_FRAMES 3       // SetFrameBufferMode: memory for the two frames' packets

extern "C" int WaitSema(int);
extern "C" int SignalSema(int);
extern "C" void SendRenderFrameToDma(FRM *, int);
void BlendPrevFrame__Fv();
void SwapGsBuffers__Fv();
void ClearPendingFrame__FP3FRM(FRM *);
extern int g_2deb1c;           // the semaphore that counts frames free to build
extern volatile int g_2deb20;  // volatile-ok: set by the render thread (FrameRenderLoop), polled by FlushFrames
extern FRM *g_2deb14;          // the last frame rendered
extern int g_2dedbc;
extern FRM B_002DEA50[FRAME_COUNT];

// Waits until the render thread has drawn every frame and is idle; for a redraw, draws the last one again into every
// buffer, then empties the frames.
void DrainRenderFrames(int redraw)
{
    for (unsigned index = 0; index < FRAME_COUNT; index++)
        WaitSema(g_2deb1c);
    for (unsigned freed = 0; freed < FRAME_COUNT; freed++)
        SignalSema(g_2deb1c);
    while (g_2deb20 == 0) {
    }
    if (redraw != 0) {
        if (g_2deb14 != 0) {
            for (int count = 0; count < REDRAW_COUNT; count++) {
                SendRenderFrameToDma(g_2deb14, 1);
                if (g_2deb14->grf & FRAME_GRF_BLEND_PREVIOUS)
                    BlendPrevFrame__Fv();
                SwapGsBuffers__Fv();
            }
            g_2dedbc = 3;
        }
        if (redraw != 0) {
            FRM *frame = B_002DEA50;
            do {
                ClearPendingFrame__FP3FRM(frame);
                frame++;
            } while (frame < B_002DEA50 + FRAME_COUNT);
        }
    }
    LeaveFrameBufferMode(BUFFER_MODE_FRAMES);
    g_2deb14 = 0;
}
