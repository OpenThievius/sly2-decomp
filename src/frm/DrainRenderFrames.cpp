#include "frm.h"

#define FRAME_COUNT 2
#define REDRAW_COUNT 3
#define FRAME_GRF_BLEND_PREVIOUS 1 // FRM::grf

extern "C" int WaitSema(int);
extern "C" int SignalSema(int);
extern "C" void LeaveFrameBufferMode(int);
void SendRenderFrameToDma(FRM *, int);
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
    unsigned index = 0;
    do {
        WaitSema(g_2deb1c);
        index++;
    } while (index < FRAME_COUNT);
    index = 0;
    do {
        SignalSema(g_2deb1c);
        index++;
    } while (index < FRAME_COUNT);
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
    LeaveFrameBufferMode(3);
    g_2deb14 = 0;
}
