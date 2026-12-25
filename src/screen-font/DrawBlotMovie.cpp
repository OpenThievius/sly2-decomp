// SPDX-License-Identifier: GPL-3.0-or-later
#include "fbsprite.h"
#include "ee.h"
#include "vifs.h"

#define UNCACHED_ACCELERATED 0x30000000
#define CACHE_LINE_MASK 0x3F
#define DEPTH_STEP 1024.0f   // the depths a slot's draws have to themselves
#define FIRST_DEPTH 16.0f
#define COLOR_ZERO 0x7F      // the zero of a slot color's bytes
#define ONE_OVER_127 0.007874016f

// SLOT::maskMode
enum MaskMode {
    MASK_BEGIN = 1,
    MASK_END = 4
};

// func_00217298's second argument: the four state changes around a mask's two draws
enum MaskPass {
    MASK_PASS_BEFORE_BEGIN = 1,
    MASK_PASS_BEFORE_END,
    MASK_PASS_AFTER_BEGIN,
    MASK_PASS_AFTER_END
};

// What a character's draw function takes: DrawMovieShapeCharacter and the others send it to VU1.
struct DRAWCONTEXT {
    int kind;
    int unknown_0x4;
    float depth;
    int unknown_0xC;
    float add[4];
    float mul[4];
};

extern "C" {
void func_001A5ED8(BLOT *);
int IsBlotMovieDrawn(BLOT *);
void func_002185D0(SPRITE *);
void AddBlotSetupPacket(BLOT *);
void func_00217298(BLOT *, int, float); // adds the draw that changes the mask state
void DrawMovieCharacter(void *, void *, DRAWCONTEXT *, int);
void ClearSl(void *);
extern VIFS g_2dea28;
}

static inline void PadToCacheLine(VIFS *vifs) {
    while ((sptr)vifs->pbCur & CACHE_LINE_MASK) { *vifs->piCur = 0; vifs->pbCur = vifs->pbCur + 4; }
}
static inline void BeginUncached(VIFS *vifs) {
    PadToCacheLine(vifs);
    vifs->pbCur = (u8 *)((uptr)vifs->pbCur | UNCACHED_ACCELERATED);
    vifs->pbMax = (u8 *)((uptr)vifs->pbMax | UNCACHED_ACCELERATED);
}
static inline void EndUncached(VIFS *vifs) {
    PadToCacheLine(vifs);
    vifs->pbCur = (u8 *)EE_PHYSICAL((uptr)vifs->pbCur);
    vifs->pbMax = (u8 *)EE_PHYSICAL((uptr)vifs->pbMax);
}
static inline float Clamp(float value, float low, float high) {
    float result = value > high ? high : value;
    return result < low ? low : result;
}
static inline void FillColors(DRAWCONTEXT *context, SLOT *slot) {
    float red = (float)slot->rgbaAdd.r - 127.0f, green = (float)slot->rgbaAdd.g - 127.0f;
    float blue = (float)slot->rgbaAdd.b - 127.0f, alpha = (float)slot->rgbaAdd.a - 127.0f;
    context->add[0] = red;
    context->add[1] = green;
    context->add[2] = blue;
    context->add[3] = alpha;
    int mulRed, mulGreen, mulBlue, mulAlpha;
    mulRed = slot->rgbaMul.r - COLOR_ZERO;
    mulGreen = slot->rgbaMul.g - COLOR_ZERO;
    mulBlue = slot->rgbaMul.b - COLOR_ZERO;
    mulAlpha = slot->rgbaMul.a - COLOR_ZERO;
    context->mul[0] = Clamp((float)mulRed * ONE_OVER_127, -1.0f, 1.0f);
    context->mul[1] = Clamp((float)mulGreen * ONE_OVER_127, -1.0f, 1.0f);
    context->mul[2] = Clamp((float)mulBlue * ONE_OVER_127, -1.0f, 1.0f);
    context->mul[3] = Clamp((float)mulAlpha * ONE_OVER_127, -1.0f, 1.0f);
}
static inline void ClearColors(DRAWCONTEXT *context) {
    context->add[0] = 0; context->add[1] = 0; context->add[2] = 0; context->add[3] = 0;
    context->mul[0] = 0; context->mul[1] = 0; context->mul[2] = 0; context->mul[3] = 0;
}

// Draws the blot's movie: queues its slots, then draws them in the list's order. A mask is drawn without color at both of
// its ends; the slot that ends it may hold a character of its own. The packets are written uncached.
extern "C" void DrawBlotMovie(BLOT *blot)
{
    func_001A5ED8(blot);
    if (!IsBlotMovieDrawn(blot)) return;
    float depth = FIRST_DEPTH;
    func_002185D0((SPRITE *)blot->asprite);
    BeginUncached(&g_2dea28);
    AddBlotSetupPacket(blot);
    SLOT *maskSlot = 0;
    DRAWCONTEXT context[2];
    for (SLOT *slot = (SLOT *)blot->sl.pvFirst; slot; slot = (SLOT *)slot->pslNext, depth += DEPTH_STEP) {
        if (slot->maskMode == MASK_BEGIN) {
            ClearColors(&context[0]);
            context[0].depth = depth;
            context[0].kind = 1;
            maskSlot = slot;
            func_00217298(blot, MASK_PASS_BEFORE_BEGIN, depth - 1.0f);
            DrawMovieCharacter(slot->pchar, &slot->xf, &context[0], slot->flag);
            func_00217298(blot, MASK_PASS_AFTER_BEGIN, context[0].depth + 1.0f);
        } else if (slot->maskMode == MASK_END) {
            ClearColors(&context[0]);
            context[0].depth = depth;
            context[0].kind = 1;
            func_00217298(blot, MASK_PASS_BEFORE_END, depth - 1.0f);
            DrawMovieCharacter(maskSlot->pchar, &maskSlot->xf, &context[0], maskSlot->flag);
            maskSlot = 0;
            func_00217298(blot, MASK_PASS_AFTER_END, context[0].depth + 1.0f);
            if (slot->pchar) {
                FillColors(&context[1], slot);
                depth += DEPTH_STEP;
                context[1].depth = depth;
                context[1].kind = 1;
                DrawMovieCharacter(slot->pchar, &slot->xf, &context[1], slot->flag);
            }
        } else if (slot->pchar) {
            FillColors(&context[0], slot);
            context[0].depth = depth;
            context[0].kind = 1;
            DrawMovieCharacter(slot->pchar, &slot->xf, &context[0], slot->flag);
        }
    }
    EndUncached(&g_2dea28);
    SLOT *slot = (SLOT *)blot->sl.pvFirst;
    while (slot) {
        SLOT *queued = slot;
        slot = (SLOT *)slot->pslNext;
        queued->pslNext = 0;
    }
    ClearSl(&blot->sl);
}
