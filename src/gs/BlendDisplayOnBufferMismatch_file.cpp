// SPDX-License-Identifier: GPL-3.0-or-later
// Retail 0X16F2D0-0X1709A8: one source file, its end from the constructor list (config/us/whole_files.tsv).
// The display (the two buffers and their flip, the interrupt handlers, the clear packets), the allocator of GS memory (ZPR) and
// the upload of bitmaps.
#include "splicesizes.h"
#include "types.h"
#include "dmachans.h"
#include "ps2inline.h"
#include "sly2.h"
#include "sw.h"
#include "critsect.h"
#include "include_asm.h"
#include "rgba.h"
#include "ee.h"
#include "gsenv.h"
#include "screen.h"
#include "stackframe.h"

#define STATIC_INIT_PRIORITY 0xFFFF

extern DBUFF B_002DEB80;

/* the GS's privileged registers at 0x12000000 (the public register map; sceGsPutDispEnv writes the same addresses): circuit 1's
   DISPFB1 and DISPLAY1 are the ones BlendDisplayOnBufferMismatch writes (it sets PMODE's EN1) */
struct GsPrivRegs {
    GsPmode pmode; u8 unknown_0x8[0x20 - 8];
    /* 0x20 */ u64 smode2;       /* sceGsPutDispEnv (the non-interlaced branch) */
    u8 unknown_0x28[0x70 - 0x28];
    GsDispFb dispfb1; u8 unknown_0x78[8];
    GsDisplay display1; u8 unknown_0x88[8];
    /* 0x90 */ u64 dispfb2;      /* sceGsPutDispEnv */
    u8 unknown_0x98[8];
    /* 0xA0 */ u64 display2;     /* sceGsPutDispEnv */
    u8 unknown_0xA8[0xE0 - 0xA8];
    /* 0xE0 */ u64 bgcolor;      /* sceGsPutDispEnv */
    u8 unknown_0xE8[0x1000 - 0xE8];
    u32 csr;
};

extern int g_2dedb0; /* the frame counter: its parity picks the buffer */

extern int g_2dedb8; /* the field the shown buffer was drawn for */

#define GS_PRIVILEGED_REGISTERS ((GsPrivRegs *)0x12000000)
/* the bits of CSR, the status register at 0x12001000, and of IMR */
#define GS_CSR_FINISH 2
#define GS_CSR_FIELD_SHIFT 13
#define GS_IMR_FINISH_MASK 0x200

#define DISPLAY_WIDTH 0x200
#define DISPLAY_HEIGHT GS_FIELD_HEIGHT
/* sceGsResetGraph's output mode */
#ifdef VERSION_EU
#define GS_VIDEO_MODE 3 /* PAL */
#else
#define GS_VIDEO_MODE 2 /* NTSC */
#endif
#define GS_DRAWING_OFFSET 0x800 /* the primitive coordinate of the frame's center */

/* When the field on screen is not the one the buffer was drawn for, shows the buffer a line off. */
void BlendDisplayOnBufferMismatch(void)
{
    s32 buffer = g_2dedb0 & 1;
    s32 field = g_2dedb8;
    GsPmode pmode = B_002DEB80.disp[buffer].pmode;

    if (field != (s32)((GS_PRIVILEGED_REGISTERS->csr >> GS_CSR_FIELD_SHIFT) & 1)) {
        GsDisplay display = B_002DEB80.disp[buffer].display;
        GsDispFb frameBuffer = B_002DEB80.disp[buffer].dispfb;
        display.dh = display.dh - 1;
        if (field != 0) {
            display.dy = display.dy + 1;
        } else {
            frameBuffer.dby = frameBuffer.dby + 1;
        }
        GS_PRIVILEGED_REGISTERS->display1 = display;
        GS_PRIVILEGED_REGISTERS->dispfb1 = frameBuffer;
        pmode.en1 = 1;
    }
    GS_PRIVILEGED_REGISTERS->pmode = pmode;
}

extern int g_2dedbc;   /* the field mode (DISPLAY_FIELD_MODE_*) */

extern int D_002BE594; /* the frames still drawn for field 0 without asking the GS */

extern int D_002BE590; /* what a rearm sets them to */

extern int B_002DFB4C; /* the vertical blank's semaphore */

extern int B_002DFB58; /* set while a thread waits for it */

extern int B_002DFB5C; /* set while a thread is flipping the buffers itself */

extern int B_002DFB60; /* set when the interrupt has flipped the buffers */

/* a PRIM value: the primitive type and its flags */
enum {
    GS_PRIM_SPRITE = 6,
    GS_PRIM_BLEND = 0x40,
    GS_PRIM_CONTEXT2 = 0x200
};

/* GS pixel formats */
enum {
    GS_PSMCT32 = 0,
    GS_PSMCT16 = 2,
    GS_PSMZ32 = 0x30
};

/* the GS registers, by the number an A+D write names them with */
enum {
    GS_RGBAQ = 0x01,
    GS_XYZ2 = 0x05,
    GS_TEX0_2 = 0x07,
    GS_XYOFFSET_1 = 0x18,
    GS_XYOFFSET_2 = 0x19,
    GS_TEXFLUSH = 0x3F,
    GS_SCISSOR_1 = 0x40,
    GS_SCISSOR_2 = 0x41,
    GS_ALPHA_1 = 0x42,
    GS_TEST_1 = 0x47,
    GS_TEST_2 = 0x48,
    GS_FBA_1 = 0x4A,
    GS_FRAME_1 = 0x4C,
    GS_FRAME_2 = 0x4D,
    GS_ZBUF_1 = 0x4E,
    GS_ZBUF_2 = 0x4F,
    GS_BITBLTBUF = 0x50,
    GS_TRXPOS = 0x51,
    GS_TRXREG = 0x52,
    GS_TRXDIR = 0x53,
    GS_FINISH = 0x61
};

/* a GIF tag's register descriptors */
enum {
    GIF_REG_AD = 0xE
};

/* g_2dedbc: what the vertical blank does to the display */
enum {
    DISPLAY_FIELD_MODE_OFF = 0,
    DISPLAY_FIELD_MODE_REARM = 1,
    DISPLAY_FIELD_MODE_CORRECT = 2,
    DISPLAY_FIELD_MODE_FLIP_IN_VBLANK = 3
};

extern "C" int iSignalSema(int);

extern "C" void sceGsPutDispEnv(void *);

void BlendDisplayOnBufferMismatch(void);

/* The vertical blank's interrupt handler: wakes who waits for it and does what the field mode says. */
s32 VBlankS_Interrupt(s32 cause)
{
    if (B_002DFB58 != 0) {
        B_002DFB58 = 0;
        iSignalSema(B_002DFB4C);
    }
    switch (g_2dedbc) {
    case DISPLAY_FIELD_MODE_REARM:
        if (B_002DFB5C == 0) {
            D_002BE594 = D_002BE590;
            BlendDisplayOnBufferMismatch();
        }
        break;
    case DISPLAY_FIELD_MODE_CORRECT:
        if (B_002DFB5C == 0) {
            BlendDisplayOnBufferMismatch();
        }
        break;
    case DISPLAY_FIELD_MODE_FLIP_IN_VBLANK: {
        s32 frameCounter = g_2dedb0 + 1;
        B_002DFB60 = 1;
        g_2dedb0 = frameCounter;
        sceGsPutDispEnv(&B_002DEB80.disp[frameCounter & 1]);
        break;
    }
    }
    MemoryBarrier();
    EnableInterrupts();
    return 0;
}

extern "C" int WaitSema(int);

/* Waits for the next vertical blank. */
void SyncVBlank(void)
{
    B_002DFB58 = 1;
    WaitSema(B_002DFB4C);
}

extern CRITSECT B_002DFB40;

extern int B_002DEDB4; /* the field the next buffer is drawn for */

extern "C" void FlushCache(int);

extern "C" void sceGsSwapDBuff(void *, int);

extern "C" void sceGsSetHalfOffset(void *, int, int, short);

extern "C" int sceGsSyncPath(int, int);

void SyncVBlank(void);

/* Ends a frame: at the vertical blank shows the buffer just drawn and sets the other up for drawing. */
void SwapGsBuffers(void)
{
    void *drawenv;
    B_002DFB5C = 1;
    SyncVBlank();
    B_002DFB5C = 0;
    g_2dedb8 = B_002DEDB4;
    if (D_002BE594 > 0) {
        B_002DEDB4 = 0;
        D_002BE594 -= 1;
    } else {
        unsigned csr = EE_REGISTER(unsigned, 0x12001000);
        unsigned bit = (csr >> GS_CSR_FIELD_SHIFT) & 1;
        B_002DEDB4 = bit == 0;
    }
    EnterCritSect(&B_002DFB40);
    if (g_2dedb0 & 1)
        drawenv = &B_002DEB80.env0;
    else
        drawenv = (&B_002DEB80.env0 + 1);
    sceGsSetHalfOffset(drawenv, GS_DRAWING_OFFSET, GS_DRAWING_OFFSET, (short)B_002DEDB4);
    FlushCache(0);
    g_2dedb0 = g_2dedb0 + 1;
    sceGsSwapDBuff(&B_002DEB80, g_2dedb0);
    if ((unsigned)(g_2dedbc - DISPLAY_FIELD_MODE_REARM) < 2U)
        BlendDisplayOnBufferMismatch();
    sceGsSyncPath(0, 0);
    LeaveCritSect(&B_002DFB40);
}

extern "C" int sceGsPutDrawEnv(void *);

/* After a time of flips in the vertical blank (a movie), sets the drawing environment that goes with the last of them. */
void RestoreGsBuffers(void)
{
    void *drawenv;
    if (g_2dedbc == DISPLAY_FIELD_MODE_FLIP_IN_VBLANK)
        g_2dedbc = DISPLAY_FIELD_MODE_CORRECT;
    if (B_002DFB60 != 0) {
        B_002DFB60 = 0;
        unsigned csr = EE_REGISTER(unsigned, 0x12001000);
        unsigned bit = (csr >> GS_CSR_FIELD_SHIFT) & 1;
        B_002DEDB4 = bit == 0;
        if (g_2dedb0 & 1)
            drawenv = (&B_002DEB80.env0 + 1);
        else
            drawenv = &B_002DEB80.env0;
        sceGsSetHalfOffset(drawenv, GS_DRAWING_OFFSET, GS_DRAWING_OFFSET, (short)B_002DEDB4);
        FlushCache(0);
        if (g_2dedb0 & 1)
            drawenv = &B_002DEB80.env0.tagNext;
        else
            drawenv = &B_002DEB80.tag0;
        sceGsPutDrawEnv(drawenv);
    }
}

extern "C" void sceGsResetGraph(int, int, int, int);

void ClearFrameBuffers(void);

/* Clears both buffers and starts the display over, whatever the name says (it is no interrupt handler). */
extern "C" void ResetDisplayBuffers(void)
{
    void *drawenv;
    s32 field;

    B_002DFB5C = 1;
    ClearFrameBuffers();
    SyncVBlank();
    B_002DFB5C = 0;
    sceGsResetGraph(0, 1, GS_VIDEO_MODE, 1);
    field = ((u32) EE_REGISTER(u32, 0x12001000) >> GS_CSR_FIELD_SHIFT) & 1;
    g_2dedbc = DISPLAY_FIELD_MODE_OFF;
    D_002BE594 = 0;
    g_2dedb8 = field;
    B_002DEDB4 = field == 0;
    if (g_2dedb0 & 1) {
        drawenv = &B_002DEB80.env0;
    } else {
        drawenv = (&B_002DEB80.env0 + 1);
    }
    sceGsSetHalfOffset(drawenv, GS_DRAWING_OFFSET, GS_DRAWING_OFFSET, (s16) B_002DEDB4);
    FlushCache(0);
    g_2dedb0 = g_2dedb0 + 1;
    sceGsSwapDBuff(&B_002DEB80, g_2dedb0);
}

extern int B_002DFB50; /* the semaphore of a drawn packet */

extern int B_002DFB54; /* set while a thread waits for it */

/* The GS's interrupt handler: its FINISH event wakes SendDmaSyncGsFinish. */
s32 ResetGs(void)
{
    if (B_002DFB54 != 0 && (EE_REGISTER(volatile u64, 0x12001000) & GS_CSR_FINISH)) {
        B_002DFB54 = 0;
        iSignalSema(B_002DFB50);
    }
    MemoryBarrier();
    EnableInterrupts();
    return -1;
}

extern "C" int sceGsGetIMR(void);

extern "C" s32 sceGsPutIMR(int);

extern "C" void func_00241728(DMACHANNEL *, QW *);

/* Sends a packet and waits until the GS has drawn it (the packet ends with a FINISH write). */
extern "C" void SendGsPacketAndWait(DMACHANNEL *channel, QW *packet)
{
    EnterCritSect(&B_002DFB40);
    B_002DFB54 = 1;
    EE_REGISTER(volatile u64, 0x12001000) |= GS_CSR_FINISH;
    sceGsPutIMR(sceGsGetIMR() & ~GS_IMR_FINISH_MASK);
    FlushCache(0);
    func_00241728(channel, packet);
    WaitSema(B_002DFB50);
    LeaveCritSect(&B_002DFB40);
}

#include "gifs.h"
#include "vifs.h"

extern "C" void AddDmaCnt__4DMAS(DMAS *);
extern "C" void EndDmaCnt__4DMAS(DMAS *);
extern "C" void AddDmaRet__4DMAS(DMAS *);
extern "C" void AddDmaEndTag(DMAS *);

extern "C" void AllocStatic__4DMASiP2QW(DMAS *, int, QW *);

extern "C" void AddPrimPack__4GIFSiiUl(GIFS *, int, int, u64);

extern "C" void PackAD__4GIFSll(GIFS *, s64, s64);

extern "C" void EndGifPacket(GIFS *);

/* what a clear packet writes */
enum {
    CLEAR_COLOR = 1,
    CLEAR_DEPTH = 2,
    CLEAR_COLOR_AND_DEPTH = 3
};

#define CLEAR_PACKET_QUADWORDS 0x25
#define CLEAR_STRIP_WIDTH 0x20

/* TEST_1: an alpha test (on or off, method 0 never passes, what a failing pixel still writes) and a depth test (method 1 always passes, 3 on
   a greater z) */
#define GS_TEST(alphaOn, alphaFail, depthMethod) ((alphaOn) | (alphaFail) << 12 | 1 << 16 | (depthMethod) << 17)
#define GS_AFAIL_FRAME_ONLY 1
#define GS_AFAIL_DEPTH_ONLY 2
#define GS_ZTEST_ALWAYS 1
#define GS_ZTEST_GREATER 3
#define GS_ALPHA_NORMAL 0x44 /* the source over the destination, by the source's alpha */

/* A packet that fills the display with a color, in sprites of 32 pixels' width: blended when the alpha's top bit is clear. */
extern "C" void BuildClearGifs__FP2QWG4RGBAi(QW *packet, RGBA *rgba, int clear)
{
    GIFS gifs;
    AllocStatic__4DMASiP2QW(&gifs, CLEAR_PACKET_QUADWORDS, packet);
    int prim = ((s8)rgba->a >= 0) ? (GS_PRIM_BLEND | GS_PRIM_SPRITE) : GS_PRIM_SPRITE;
    AddPrimPack__4GIFSiiUl(&gifs, prim, 1, GIF_REG_AD);
    PackAD__4GIFSll(&gifs, GS_RGBAQ, (u64)rgba->r | ((u64)rgba->g << 8) | ((u64)rgba->b << 16) | ((u64)rgba->a << 24));
    s64 test;
    switch (clear) {
    case CLEAR_COLOR: test = GS_TEST(1, GS_AFAIL_FRAME_ONLY, GS_ZTEST_ALWAYS); break;
    case CLEAR_DEPTH: test = GS_TEST(1, GS_AFAIL_DEPTH_ONLY, GS_ZTEST_ALWAYS); break;
    case CLEAR_COLOR_AND_DEPTH: test = GS_TEST(0, 0, GS_ZTEST_ALWAYS); break;
    }
    PackAD__4GIFSll(&gifs, GS_TEST_1, test);
    PackAD__4GIFSll(&gifs, GS_ALPHA_1, GS_ALPHA_NORMAL);
    for (int x = 0; x < DISPLAY_WIDTH; x += CLEAR_STRIP_WIDTH) {
        PackAD__4GIFSll(&gifs, GS_XYZ2, ((x + 0x700) << 4) | ((s64)GS_FIELD_TOP_SUBPIXELS << 16)); /* 12.4 fixed point around the drawing offset */
        PackAD__4GIFSll(&gifs, GS_XYZ2, ((x + 0x700 + CLEAR_STRIP_WIDTH) << 4) | ((s64)GS_FIELD_BOTTOM_SUBPIXELS << 16));
    }
    PackAD__4GIFSll(&gifs, GS_TEST_1, GS_TEST(0, 0, GS_ZTEST_GREATER));
    EndGifPacket(&gifs);
}

extern "C" void EndPrim__4GIFSi(GIFS *, int);

/* A packet that sets FBA_1: whether every pixel written gets its alpha's top bit set. */
extern "C" void BuildFbaGif(int count, QW *buffer, int value)
{
    GIFS gifs;
    AllocStatic__4DMASiP2QW(&gifs, count, buffer);
    AddPrimPack__4GIFSiiUl(&gifs, 0, 1, GIF_REG_AD);
    PackAD__4GIFSll(&gifs, GS_FBA_1, value);
    EndPrim__4GIFSi(&gifs, 1);
}

extern QW B_002DFB00[2];

extern QW B_002DFB20[2];

/* a texture register over a frame buffer: 1024 by 1024 texels, with their alpha */
#define FRAME_TEXTURE_SIZE_BITS 0x6A8000000UL

/* The two packets that make one and the other frame buffer the texture of drawing context 2. */
extern "C" void BuildFrameTextureGifs(void)
{
    DRAWENV *current;
    DRAWENV *other;
    if (g_2dedb0 & 1) {
        current = &B_002DEB80.env0;
        other = current + 1;
    } else {
        current = (&B_002DEB80.env0 + 1);
        other = current - 1;
    }
    GIFS currentGifs;
    AllocStatic__4DMASiP2QW(&currentGifs, 2, B_002DFB00);
    AddPrimPack__4GIFSiiUl(&currentGifs, 0, 1, GIF_REG_AD);
    PackAD__4GIFSll(&currentGifs, GS_TEX0_2, (current->frame.ul & 0x1FF) << 5 | (current->frame.ul >> 16 & 0x3F) << 14 | FRAME_TEXTURE_SIZE_BITS);
    EndGifPacket(&currentGifs);
    GIFS otherGifs;
    AllocStatic__4DMASiP2QW(&otherGifs, 2, B_002DFB20);
    AddPrimPack__4GIFSiiUl(&otherGifs, 0, 1, GIF_REG_AD);
    PackAD__4GIFSll(&otherGifs, GS_TEX0_2, (other->frame.ul & 0x1FF) << 5 | (other->frame.ul >> 16 & 0x3F) << 14 | FRAME_TEXTURE_SIZE_BITS);
    EndGifPacket(&otherGifs);
}

struct GSTEX0 {
    u64 TBP0 : 14;
    u64 TBW : 6;
    u64 PSM : 6;
    u64 TW : 4;
    u64 TH : 4;
    u64 TCC : 1;
    u64 TFX : 2;
    u64 CBP : 14;
    u64 CPSM : 4;
    u64 CSM : 1;
    u64 CSA : 5;
    u64 CLD : 3;
};

/* the current and the other frame buffer, each as FRAME and TEX0 words of 32-bit and of 16-bit pixels: what the VU code gets */
struct VIFBUF { int frame[2]; int tex0[2]; int frame16[2]; int tex0For16[2]; };

extern "C" void WriteVifDirectRef(VIFS *, int, QW *, int);

extern "C" void AddVifBaseOffset__4VIFSii(VIFS *, int, int);

extern "C" void AddVifUnpack__4VIFS3UPKiPvi(VIFS *, int, int, void *, int);

/* The packets of a drawing environment for this frame: the registers of both drawing contexts, with a mask of the frame buffer bits
   left alone, and the unpack of the frame buffers' words into VU memory. */
extern "C" void BuildDrawEnvGifs(int gifQuadwords, QW *gifPacket, int vifQuadwords, QW *vifPacket, int frameMask)
{
    DRAWENV *environment;
    DRAWENV *otherEnvironment;
    if (g_2dedb0 & 1) {
        environment = (&B_002DEB80.env0 + 1);
        otherEnvironment = environment - 1;
    } else {
        environment = &B_002DEB80.env0;
        otherEnvironment = environment + 1;
    }
    GIFS gifs;
    AllocStatic__4DMASiP2QW(&gifs, gifQuadwords, gifPacket);
    AddPrimPack__4GIFSiiUl(&gifs, 0, 1, GIF_REG_AD);
    PackAD__4GIFSll(&gifs, GS_FRAME_1,
                    environment->frame.f.FBP | (environment->frame.f.FBW << 16) | (environment->frame.f.PSM << 24) | ((u64)frameMask << 32));
    PackAD__4GIFSll(&gifs, GS_ZBUF_1, environment->zbuf);
    PackAD__4GIFSll(&gifs, GS_XYOFFSET_1, environment->xyoffset);
    PackAD__4GIFSll(&gifs, GS_SCISSOR_1, environment->scissor);
    PackAD__4GIFSll(&gifs, GS_TEST_1, environment->test);
    AddPrimPack__4GIFSiiUl(&gifs, GS_PRIM_CONTEXT2, 1, GIF_REG_AD);
    PackAD__4GIFSll(&gifs, GS_FRAME_2,
                    environment->frame.f.FBP | (environment->frame.f.FBW << 16) | (environment->frame.f.PSM << 24) | ((u64)frameMask << 32));
    PackAD__4GIFSll(&gifs, GS_ZBUF_2, environment->zbuf);
    PackAD__4GIFSll(&gifs, GS_XYOFFSET_2, environment->xyoffset);
    PackAD__4GIFSll(&gifs, GS_SCISSOR_2, environment->scissor);
    PackAD__4GIFSll(&gifs, GS_TEST_2, environment->test);
    EndGifPacket(&gifs);

    VIFBUF buf;
    memset(&buf, 0, sizeof(buf));
    GSFRAME frame;
    GSTEX0 tex0;
    frame = environment->frame.f;
    tex0.TBP0 = frame.FBP << 5;
    tex0.TBW = frame.FBW;
    tex0.PSM = GS_PSMCT32;
    tex0.TW = 10;
    tex0.TH = 10;
    tex0.TCC = 1;
    tex0.TFX = 0;
    buf.frame[0] = *(int *)&frame;
    buf.tex0[0] = *(int *)&tex0;
    frame.PSM = GS_PSMCT16;
    tex0.PSM = GS_PSMCT16;
    buf.frame16[0] = *(int *)&frame;
    buf.tex0For16[0] = *(int *)&tex0;
    frame = otherEnvironment->frame.f;
    tex0.TBP0 = frame.FBP << 5;
    tex0.TBW = frame.FBW;
    tex0.PSM = GS_PSMCT32;
    buf.frame[1] = *(int *)&frame;
    buf.tex0[1] = *(int *)&tex0;
    frame.PSM = GS_PSMCT16;
    tex0.PSM = GS_PSMCT16;
    buf.frame16[1] = *(int *)&frame;
    buf.tex0For16[1] = *(int *)&tex0;

    VIFS vifs;
    AllocStatic__4DMASiP2QW(&vifs, vifQuadwords, vifPacket);
    AddDmaCnt__4DMAS(&vifs);
    WriteVifDirectRef(&vifs, gifQuadwords, gifPacket, 0);
    AddVifBaseOffset__4VIFSii(&vifs, 0, 0);
    AddVifUnpack__4VIFS3UPKiPvi(&vifs, 0xC, 2, &buf, 0xB);
    EndDmaCnt__4DMAS(&vifs);
    AddDmaRet__4DMAS(&vifs);
}

extern QW B_002DF740[];

extern QW B_002DF800[];

extern QW B_002DF880[];

extern QW B_002DF940[];

extern QW B_002DF9C0[];

extern QW B_002DFA80[];

extern int g_2be598; /* the frame masks of the second and the third environment */

extern int g_2be59c;

#define DRAW_ENVIRONMENT_GIF_QUADWORDS 0xC
#define DRAW_ENVIRONMENT_VIF_QUADWORDS 8

extern "C" void BuildAllDrawEnvGifs(void)
{
    BuildDrawEnvGifs(DRAW_ENVIRONMENT_GIF_QUADWORDS, B_002DF740, DRAW_ENVIRONMENT_VIF_QUADWORDS, B_002DF800, 0);
    BuildDrawEnvGifs(DRAW_ENVIRONMENT_GIF_QUADWORDS, B_002DF880, DRAW_ENVIRONMENT_VIF_QUADWORDS, B_002DF940, g_2be598);
    BuildDrawEnvGifs(DRAW_ENVIRONMENT_GIF_QUADWORDS, B_002DF9C0, DRAW_ENVIRONMENT_VIF_QUADWORDS, B_002DFA80, g_2be59c);
    BuildFrameTextureGifs();
}

extern QW B_002DEDC0[];

extern QW B_002DF260[];

extern QW B_002DF010[];

extern QW B_002DF4B0[];

extern QW B_002DF700[];

extern QW B_002DF720[];

extern "C" void sceGsSetDefDBuff(void *, int, int, int, int, int, int);

extern "C" int NewSema(int, int);

extern "C" void AddIntcHandler(int, int (*)(int), int);

extern "C" s32 EnableIntc(int);

#define INTERRUPT_CAUSE_GS 0
#define INTERRUPT_CAUSE_VBLANK_START 2
#define OPAQUE_BLACK 0x80000000

/* Sets up the GS: the two buffers, the clear packets, the semaphores and the two interrupt handlers. */
void StartupGs(void)
{
    InitCritSect(&B_002DFB40);
    sceGsResetGraph(0, 1, GS_VIDEO_MODE, 1);
    sceGsSetDefDBuff(&B_002DEB80, GS_PSMCT32, DISPLAY_WIDTH, DISPLAY_HEIGHT, 3, GS_PSMZ32, 0);
    /* both display environments: circuit 1 off (PMODE EN1), the fixed blend alpha at 0x80 and used (ALP, MMOD) */
    sptr address = (sptr)&B_002DEB80;
    do {
        int *pmode = (int *)address;
        *pmode &= -2;
        ((unsigned char *)pmode)[1] = 0x80;
        *pmode |= 0x20;
        address += sizeof(DISPENV);
    } while (address < (sptr)&B_002DEB80.disp[2]);
    u32 color;
    color = OPAQUE_BLACK;
    BuildClearGifs__FP2QWG4RGBAi(B_002DEDC0, (RGBA *)&color, CLEAR_COLOR_AND_DEPTH);
    color = OPAQUE_BLACK;
    BuildClearGifs__FP2QWG4RGBAi(B_002DF260, (RGBA *)&color, CLEAR_COLOR_AND_DEPTH);
    color = OPAQUE_BLACK;
    BuildClearGifs__FP2QWG4RGBAi(B_002DF010, (RGBA *)&color, CLEAR_DEPTH);
    color = OPAQUE_BLACK;
    BuildClearGifs__FP2QWG4RGBAi(B_002DF4B0, (RGBA *)&color, CLEAR_COLOR);
    BuildFbaGif(2, B_002DF700, 1);
    BuildFbaGif(2, B_002DF720, 0);
    BuildAllDrawEnvGifs();
    B_002DFB4C = NewSema(0, 1);
    B_002DFB50 = NewSema(0, 1);
    AddIntcHandler(INTERRUPT_CAUSE_VBLANK_START, VBlankS_Interrupt, 0);
    EnableIntc(INTERRUPT_CAUSE_VBLANK_START);
    AddIntcHandler(INTERRUPT_CAUSE_GS, (int (*)(int))ResetGs, 0);
    EnableIntc(INTERRUPT_CAUSE_GS);
    ResetDisplayBuffers();
    EE_REGISTER(volatile int, 0x10003010) = 0;
}

extern "C" s32 func_002417F0(DMACHANNEL *, int, int);

/* Sends a packet once for each of the two buffers and waits for it to go out. */
extern "C" void SendPacketToBothBuffers(QW *packet)
{
    int buffer = 0;
    EnterCritSect(&B_002DFB40);
    FlushCache(0);
    do {
        QW *drawenv;
        if ((buffer + g_2dedb0) & 1)
            drawenv = &B_002DEB80.tag0;
        else
            drawenv = &B_002DEB80.env0.tagNext;
        buffer++;
        sceGsPutDrawEnv(drawenv);
        func_00241728(g_2de598, packet);
    } while (buffer < 2);
    func_002417F0(g_2de598, 0, 0);
    LeaveCritSect(&B_002DFB40);
}

extern "C" void AddDmaRefs__4DMASiP2QW(DMAS *, int, QW *);

extern "C" void DetachPacketBuffer(DMAS *, int *, QW **);

/* Clears both buffers. */
void ClearFrameBuffers(void)
{
    DMAS dmas __attribute__((aligned(16)));
    QW packet[2];
    AllocStatic__4DMASiP2QW(&dmas, 2, packet);
    AddDmaRefs__4DMASiP2QW(&dmas, CLEAR_PACKET_QUADWORDS, B_002DF260);
    AddDmaEndTag(&dmas);
    DetachPacketBuffer(&dmas, 0, 0);
    SendPacketToBothBuffers(packet);
}

INCLUDE_ASM(0X1703B8);

/* The smallest power of two that holds value, as its exponent (at most 31). */
unsigned NLog2(unsigned value)
{
    unsigned count = 0;
    unsigned bit = 1;
    while (bit < value && count < 0x1F) {
        bit <<= 1;
        count++;
    }
    return count;
}

struct LO;

enum ZPK { ZPK_UNKNOWN };

#include "zpr.h"

/* the pages of GS memory, in blocks of 0x40 words */
#define ZPR_PAGE_BLOCKS 0x80
#define ZPR_SIZE_CLASSES 8

void InitZpr(ZPR *zpr, ZPK firstBlock, LO *object)
{
    memset(zpr, 0, sizeof(ZPR));
    zpr->cur = firstBlock;
    zpr->field_0x0 = firstBlock;
    zpr->field_0x8 = object;
}

/* The size class of a run of blocks: log2 of its length, rounded up (-1 for none). */
extern "C" int ICeilLog2(int value)
{
    if (value >= 9) {
        if (value >= 0x21) {
            if (value < 0x41) return 6;
            return 7;
        }
        if (value < 0x11) return 4;
        return 5;
    }
    if (value >= 3) {
        if (value < 5) return 2;
        return 3;
    }
    if (value == 0) return -1;
    return value >= 2;
}

/* Gives the rest of the cursor's page to the free lists and moves the cursor to the next page. */
extern "C" void FlushZprPage(ZPR *zpr)
{
    if ((zpr->cur & (ZPR_PAGE_BLOCKS - 1)) != 0) {
        CHUNK *chunk = &zpr->chunks[zpr->count++];
        chunk->start = zpr->cur;
        int end = (zpr->cur + ZPR_PAGE_BLOCKS - 1) & -ZPR_PAGE_BLOCKS;
        zpr->cur = end;
        chunk->end = end;
        int sizeClass = ICeilLog2(end - chunk->start);
        chunk->next = zpr->free[sizeClass];
        zpr->free[sizeClass] = chunk;
    }
}

/* Takes count blocks: the first chunk of the smallest free size class that fits, whose rest moves to the class of what is left;
   with none, the cursor advances, after flushing the page the blocks would not fit in. */
extern "C" int AllocZpr(ZPR *zpr, int count)
{
    int block;
    for (unsigned sizeClass = ICeilLog2(count - 1) + 1;; sizeClass++) {
        if (sizeClass >= ZPR_SIZE_CLASSES) {
            if (((zpr->cur + count) & -ZPR_PAGE_BLOCKS) != (zpr->cur & -ZPR_PAGE_BLOCKS))
                FlushZprPage(zpr);
            block = zpr->cur;
            zpr->cur = block + count;
            break;
        }
        CHUNK *chunk = zpr->free[sizeClass];
        if (chunk != 0) {
            block = chunk->start;
            chunk->start = block + count;
            if (chunk->start == chunk->end) {
                zpr->free[sizeClass] = chunk->next;
            } else {
                unsigned restClass = ICeilLog2(chunk->end - chunk->start);
                if (restClass != sizeClass) {
                    zpr->free[sizeClass] = chunk->next;
                    chunk->next = zpr->free[restClass];
                    zpr->free[restClass] = chunk;
                }
            }
            break;
        }
    }
    return block;
}

extern "C" void AddGifImageTag(GIFS *, int);

/* The registers and the tag of an image transfer to GS memory; the pixels follow. */
void BuildImageGifs(int block, int bufferWidth, int pixelFormat, int width, int height, int quadwordCount, GIFS *gifs)
{
    AddPrimPack__4GIFSiiUl(gifs, 0, 1, GIF_REG_AD);
    PackAD__4GIFSll(gifs, GS_BITBLTBUF, (s64)block << 32 | (s64)bufferWidth << 48 | (s64)pixelFormat << 56);
    PackAD__4GIFSll(gifs, GS_TRXPOS, 0);
    PackAD__4GIFSll(gifs, GS_TRXREG, (s64)width | (s64)height << 32);
    PackAD__4GIFSll(gifs, GS_TRXDIR, 0);
    AddGifImageTag(gifs, quadwordCount);
}

struct GSB;

int FBuildUploadBitmapGifs(int, GSB *, GIFS *);

/* The Splice stack frame: its constructor writes nothing (it calls InitStackImpl); the declared copy constructor makes it a
   BLKmode aggregate in g++ 2.95, which takes the 16-byte stack slot retail gives it (docs/contributing/exceptions.md "Frames"). */
struct SFRAME { int unknown_0x0; QW *packet; SFRAME() {} SFRAME(const SFRAME &); };

extern int B_003DCF98; /* the counts the packet's room is taken from */

extern int B_003DCF9C;

extern "C" void AllocateTempPacketBuffer(DMAS *, int);

/* Uploads the bitmaps of group 1 and waits until the GS has them. */
extern "C" void UploadBitmaps__FiP3GSB(GSB *gsb)
{
    GIFS gifs;
    SFRAME frame;
    CStackFrame_Construct(&frame);
    AllocateTempPacketBuffer(&gifs, (B_003DCF9C * 3 + B_003DCF98) * 8 | 4);
    AddDmaCnt__4DMAS(&gifs);
    if (FBuildUploadBitmapGifs(1, gsb, &gifs) != 0) {
        AddPrimPack__4GIFSiiUl(&gifs, 0, 1, GIF_REG_AD);
        PackAD__4GIFSll(&gifs, GS_TEXFLUSH, 0);
        PackAD__4GIFSll(&gifs, GS_FINISH, 0);
        EndGifPacket(&gifs);
        AddDmaEndTag(&gifs);
        DetachPacketBuffer(&gifs, 0, &frame.packet);
        SendGsPacketAndWait(g_2de598, frame.packet);
    }
    CStackFrame_Destructor(&frame, 2);
}

/* Places the bitmaps of group 1 in GS memory without uploading them. */
extern "C" void func_00170828(GSB *gsb)
{
    FBuildUploadBitmapGifs(1, gsb, 0);
}

extern "C" SLOTHEAP *CreateSlotheapSwAlign(SLOTHEAP *, int, int, int);

extern int B_002DD2E0;

extern int B_002DD2E4;

extern int B_002DD2E8;

extern int B_002DD2EC;

extern int B_002DD2F0;

extern int B_002DD2F4;

extern SLOTHEAP B_004520A8;

extern SLOTHEAP B_004520D0;

extern SLOTHEAP B_004520F8;

extern SLOTHEAP B_00452120;

extern SLOTHEAP B_00452148;

extern SLOTHEAP B_00452170;

/* The static initializer: counts this file in as a user of each script node heap; the first user creates the heap. */
extern "C" void StaticInitSlotheaps_170850(int initialize, int priority)
{
    if ((priority == STATIC_INIT_PRIORITY) && (initialize != 0)) {
        if (++B_002DD2E0 == 1) {
            CreateSlotheapSwAlign(&B_004520A8, PAIR_SIZE, 0x2000, 0x10);
        }
        if (++B_002DD2E4 == 1) {
            CreateSlotheapSwAlign(&B_004520D0, VARB_SIZE, 0x800, 0x10);
        }
        if (++B_002DD2E8 == 1) {
            CreateSlotheapSwAlign(&B_004520F8, FRAME_SIZE, 0x200, 0x10);
        }
        if (++B_002DD2EC == 1) {
            CreateSlotheapSwAlign(&B_00452120, PROC_SIZE, 0x800, 0x10);
        }
        if (++B_002DD2F0 == 1) {
            CreateSlotheapSwAlign(&B_00452148, SIDEBAG_SIZE, 0xC8, 0x10);
        }
        if (++B_002DD2F4 == 1) {
            CreateSlotheapSwAlign(&B_00452170, METHOD_SIZE, 0x100, 0x10);
        }
    }
}

extern "C" void StaticInitSlotheaps_170850_thunk(void)
{
    StaticInitSlotheaps_170850(1, STATIC_INIT_PRIORITY);
}
