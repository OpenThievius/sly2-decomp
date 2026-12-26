// SPDX-License-Identifier: GPL-3.0-or-later
#include "clock.h"
#include "fbsprite.h"
#include "sema.h"
#include "vifs.h"
#ifdef __mips__
struct FRM_1C9190 { u8 unknown_0x0[0x24]; int mark; u8 unknown_0x28[8]; int grf; };
#else
/* host: the frame's mark is the packet cursor, a pointer; the fixed offsets are retail's 4-byte layout */
#include "frm.h"
typedef FRM FRM_1C9190;
#endif
extern "C" {
int WaitSema(int);
int SignalSema(int);
int ReferSemaStatus(int, SEMAPARAM *);
float sinf(float);
void *memset(void *, int, unsigned int);
void DrawLoadingLogo(void *, AFFINE2D *, float);
void CloseFrame__Fv();
void OpenFrame__Fv();
void MarkClockTick__FP5CLOCK(CLOCK *, int);
void AddDmaCnt__4DMAS(VIFS *);
void AddVifDirect__4VIFSiP2QWi(VIFS *, int, void *, int);
void EndDmaCnt__4DMAS(VIFS *);
extern int B_003D3A3C;
extern int B_003D3A40;
extern int B_003D3A44;
extern int g_2deb18;
extern int g_2dedbc;
extern int g_2be538;
extern float *g_2dd314;
extern float g_2c10b4;
extern float g_2c10b0;
extern int g_2c10a0, g_2c10a4, g_2c10a8, g_2c10ac;
extern float g_2c10c0[];
extern float g_2bbb60[];
extern VIFS g_2dea28;
extern FRM_1C9190 *g_2dea4c;
extern char B_002DF260[];
extern char B_002DEA00[];
}

#ifdef __mips__
static inline void SetFrameMark(QW *mark)
{
    g_2dea4c->mark = (int)mark;
}
#else
static inline void SetFrameMark(QW *mark)
{
    g_2dea4c->pqwVifSend = mark;
}
#endif

static inline void InitXf(AFFINE2D *pxf)
{
    memset(pxf, 0, sizeof(*pxf));
    pxf->d = 1.0f;
}

// Retail: the outer loop waits on the start semaphore; the inner loop opens a frame, sends the VIF packet, then polls the stop
// semaphore and, while it is not signalled, draws the pulsing logo. The test sits at the bottom of the rotated inner loop, which
// a `for (;;)` with the exit `if ... break` at its head gives. The frame flag is cleared inside that exit branch: the access to
// g_2dea4c then counts at inner-loop depth, which gives its hoisted high part the priority that puts it in $s3 (as in retail)
// ahead of the coefficient table and the clock; written after the loop it lands in $s6 and the pointer and -2 swap $v1/$a0.
// SetFrameMark is inline so the mark is read before g_2dea4c (retail's load order).
extern "C" void LoadingLogoThread()
{
    SEMAPARAM status;
    AFFINE2D xf;
    for (;;) {
        WaitSema(B_003D3A3C);
        g_2dedbc = 0;
        for (;;) {
            MarkClockTick__FP5CLOCK(&g_2dded0, 1);
            OpenFrame__Fv();
            SetFrameMark((QW *)g_2dea28.pbCur);
            g_2dea28.field_0x20 = 1;
            AddDmaCnt__4DMAS(&g_2dea28);
            AddVifDirect__4VIFSiP2QWi(&g_2dea28, 0x25, B_002DF260, 0);
            EndDmaCnt__4DMAS(&g_2dea28);
            ReferSemaStatus(B_003D3A40, &status);
            if (status.count != 0) {
                g_2dea4c->grf &= ~1;
                break;
            }
            float elapsed = g_2dded0.tReal - *g_2dd314;
            float scale = g_2c10b0 * sinf(elapsed * g_2c10b4) + 1.0f;
            InitXf(&xf);
            xf.a = (float)g_2c10a0 * scale;
            xf.d = (float)g_2c10a4 * scale;
            xf.e = (float)g_2c10a8;
            xf.f = (float)g_2c10ac;
            float alpha = g_2c10c0[0] + elapsed * (g_2c10c0[1] + elapsed * g_2c10c0[2]);
            float low = g_2bbb60[0];
            float high = g_2bbb60[1];
            if (alpha < low)
                alpha = low;
            else if (high < alpha)
                alpha = high;
            DrawLoadingLogo(B_002DEA00, &xf, alpha);
            CloseFrame__Fv();
            g_2be538++;
        }
        CloseFrame__Fv();
        g_2be538++;
        do {
            ReferSemaStatus(g_2deb18, &status);
        } while (status.count == 0);
        WaitSema(B_003D3A40);
        SignalSema(B_003D3A44);
    }
}
