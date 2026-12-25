// SPDX-License-Identifier: GPL-3.0-or-later
// Draws the beacon over an object of the level: a base, a beam and a head, with its text above.
// Retail 0X22A908-0X22B040: one source file, its end from the constructor list (config/us/whole_files.tsv).
#include "splicesizes.h"
#include "sly2.h"
#include "so.h"
#include "alo.h"
#include "sw.h"
#include "cm.h"
#include "clock.h"
#include "clq.h"
#include "lm.h"
#include "rgba.h"
#include "matrix3q.h"
#include "ps2inline.h"
#include "vu0inline.h"

#define STATIC_INIT_PRIORITY 0xFFFF // the priority g++ gives static constructors without one
#define TEXT_BACK_COLOR 0x80603030 // RGBA words, alpha in the top byte
#define TEXT_COLOR 0xFFC0C0C0

struct JOB;

/* what a beacon points at: the string id sits two links away */
struct BEACONTEXT { u8 unknown_0x0[0x6C]; s32 stringId; };
struct BEACONSOURCE { u8 unknown_0x0[0x7C]; BEACONTEXT *text; };

enum BeaconKind {
    BEACON_KIND_NO_JOB = 0,   // shown while no job runs
    BEACON_KIND_JOB = 1,      // shown while one does
    BEACON_KIND_ALL_CLUES = 2 // shown while no job runs, every clue is found, the gadget is not acquired and the job's end task is done
};

struct BEACON : SO {
    /* 0x150 */ s32 kind; /* BeaconKind */
    u8 unknown_0x154[0xC];
    /* 0x160 */ BEACONSOURCE *source;
    u8 unknown_0x164[0x4];
    /* 0x168 */ LO *target;
    /* 0x16C */ ALO *head;
    /* 0x170 */ ALO *beam;
    /* 0x174 */ ALO *base;
    u8 unknown_0x178[0x8];
    /* 0x180 */ f32 height; /* how far above the target the beam ends (UpdateBeaconHeight) */
    /* 0x184 */ s32 gadget; /* -1 for none */
    /* 0x188 */ JOB *job;
};

extern "C" void func_001F3C70(SO *);

extern "C" int FGadgetAcquired(int);

extern "C" int FEndTaskComplete(JOB *);

extern "C" void UpdateBeaconHeight(BEACON *);

extern "C" QW PosLoWorld(LO *);

extern "C" MATRIX3Q *PmatLoWorld(LO *);

extern "C" void FindClosestPointOnSegment(QW, QW, QW, QW *, float *, float *);

extern "C" VECTOR *__as__6VECTORG9VU_VECTOR(VECTOR *, QW);

extern "C" void func_001A5EE8(ALO *, MATRIX4 *, float, float);

extern "C" void func_001A5FB8(ALO *, QW, QW, float, float);

extern "C" char *PchzStringFromId(SW *, int);

extern "C" void bevy_camera_cm_screen_px_ps2(QW pos, float scale, char *pchz, RGBA *backColor, RGBA *textColor);

extern "C" SW B_003DD490;

extern "C" QW g_2a2dc0;

extern "C" LM g_2bbb60;

extern "C" f32 D_002C4494;

extern "C" f32 D_002C4498;

extern "C" f32 D_002C449C;

// the ramps of the glow and the text over time, and of the scale over the camera's distance
extern "C" CLQ D_002C44A0;

extern "C" CLQ D_002C44B0;

extern "C" CLQ D_002C44C0;

extern "C" LM D_002C44D0;

extern "C" f32 D_002C44D8;

static inline float Max(float a, float b) { return a > b ? a : b; }

static inline float EvaluateClq(const CLQ *pclq, float u)
{
    return pclq->g0 + u * (pclq->g1 + u * pclq->g2);
}

static inline float GLimitLm(const LM *plm, float g)
{
    float gMin = plm->gMin;
    float gMax = plm->gMax;
    if (g < gMin)
        return gMin;
    if (gMax < g)
        return gMax;
    return g;
}

/* g held between 0 and 1 (g_2bbb60) */
static inline float LimitUnit(float g)
{
    return GLimitLm(&g_2bbb60, g);
}

static inline void ScaleMatrix3(MATRIX3Q *pmatOut, const MATRIX3Q *pmat, QW quadScale)
{
    MATRIX3Q mat;
    mat.row[0] = VectorScaleXByReference(pmat->row[0], quadScale);
    mat.row[1] = VectorScaleXByReference(pmat->row[1], quadScale);
    mat.row[2] = VectorScaleXByReference(pmat->row[2], quadScale);
    memcpy(pmatOut, &mat, sizeof(MATRIX3));
}

// Draws the beacon unless its kind hides it: its parts scaled by the camera's distance, fading in, then its text.
extern "C" void DrawBeacon(BEACON *beacon)
{
    func_001F3C70(beacon);
    float fadeTime = Max(B_003DD490.field_0x4750 + D_002C4494, B_003DD490.tL3 + D_002C4498);
    float glow = LimitUnit(EvaluateClq(&D_002C44A0, g_2dded0.t - fadeTime));
    fadeTime = B_003DD490.field_0x4750 + D_002C449C;
    float textAlpha = LimitUnit(EvaluateClq(&D_002C44B0, g_2dded0.t - fadeTime));
    switch (beacon->kind) {
    case BEACON_KIND_NO_JOB:
        if (B_003DD490.pjobCurrent)
            glow = textAlpha = 0.0f;
        break;
    case BEACON_KIND_ALL_CLUES:
        if (B_003DD490.cclueFound < B_003DD490.cclueMax || B_003DD490.pjobCurrent ||
            (beacon->gadget != -1 && FGadgetAcquired(beacon->gadget)) || (beacon->job && !FEndTaskComplete(beacon->job)))
            glow = textAlpha = 0.0f;
        break;
    case BEACON_KIND_JOB:
        if (!B_003DD490.pjobCurrent)
            glow = textAlpha = 0.0f;
        break;
    }
    if (glow != 0.0f) {
        UpdateBeaconHeight(beacon);
        QW cameraPosition = B_002DDF40.mat.row[3];
        QW pos = PosLoWorld(beacon->target);
        QW topPosition = ScaleAddX(pos, g_2a2dc0, VectorHolderFromMemory(beacon->height).m_q);
        float distance;
        FindClosestPointOnSegment(cameraPosition, pos, topPosition, 0, 0, &distance);
        float scale = GLimitLm(&D_002C44D0, EvaluateClq(&D_002C44C0, distance));
        QW headPosition = ScaleAddX(topPosition, g_2a2dc0, VectorHolderFromFloat(scale * D_002C44D8).m_q);
        MATRIX4 mat;
        if (beacon->head) {
            MATRIX3Q scaledRotation;
            ScaleMatrix3(&scaledRotation, PmatLoWorld(beacon->head), VectorHolderFromFloat(scale).m_q);
            MATRIX4 *pmat = &mat; // retail: mat's address in a register for the rows and mat[3][3], sp-relative stores for the three w lanes
            __as__6VECTORG9VU_VECTOR((VECTOR *)&pmat->row[3], headPosition);
            pmat->row[0] = scaledRotation.row[0];
            pmat->row[1] = scaledRotation.row[1];
            pmat->row[2] = scaledRotation.row[2];
            mat.mat[2][3] = 0.0f;
            mat.mat[1][3] = 0.0f;
            mat.mat[0][3] = 0.0f;
            pmat->mat[3][3] = 1.0f;
            func_001A5EE8(beacon->head, &mat, glow, glow);
        }
        if (beacon->beam)
            func_001A5FB8(beacon->beam, pos, headPosition, scale, glow);
        if (beacon->base) {
            MATRIX3Q scaledRotation;
            ScaleMatrix3(&scaledRotation, PmatLoWorld(beacon->base), VectorHolderFromFloat(scale).m_q);
            MATRIX4 *pmat = &mat; // retail: mat's address in a register for the rows and mat[3][3], sp-relative stores for the three w lanes
            __as__6VECTORG9VU_VECTOR((VECTOR *)&pmat->row[3], pos);
            pmat->row[0] = scaledRotation.row[0];
            pmat->row[1] = scaledRotation.row[1];
            pmat->row[2] = scaledRotation.row[2];
            mat.mat[2][3] = 0.0f;
            mat.mat[1][3] = 0.0f;
            mat.mat[0][3] = 0.0f;
            pmat->mat[3][3] = 1.0f;
            func_001A5EE8(beacon->base, &mat, glow, glow);
        }
        if (0.0f < textAlpha && beacon->source && beacon->source->text && beacon->source->text->stringId != -1) {
            float textHeight = beacon->head ? scale * beacon->head->globset.radius : 0.0f;
            QW textPosition = ScaleAddXScaleFirst(headPosition, g_2a2dc0, VectorHolderFromFloat(textHeight).m_q);
            RGBA backColor;
            RGBA textColor;
            *(u32 *)&backColor = TEXT_BACK_COLOR;
            *(u32 *)&textColor = TEXT_COLOR;
            backColor.a = (int)(textAlpha * backColor.a);
            textColor.a = (int)(textAlpha * textColor.a);
            RGBA backColorCopy = backColor;
            RGBA textColorCopy = textColor;
            bevy_camera_cm_screen_px_ps2(textPosition, scale, PchzStringFromId(&B_003DD490, beacon->source->text->stringId), &backColorCopy, &textColorCopy);
        }
    }
}

s32 CreateSlotheapSwAlign(s32 *, s32, s32, s32);
extern s32 B_002DD2E0;
extern s32 B_002DD2E4;
extern s32 B_002DD2E8;
extern s32 B_002DD2EC;
extern s32 B_002DD2F0;
extern s32 B_002DD2F4;
extern s32 B_004520A8;
extern s32 B_004520D0;
extern s32 B_004520F8;
extern s32 B_00452120;
extern s32 B_00452148;
extern s32 B_00452170;

// The static initializer: counts this module in as a user of each script node heap; the first user creates the heap.
void func_0022AEE8(s32 initialize, s32 priority) {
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

void func_0022B020(void) {
    func_0022AEE8(1, STATIC_INIT_PRIORITY);
}
