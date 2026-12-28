// SPDX-License-Identifier: GPL-3.0-or-later
// Draws the beacon over an object of the level: a base, a beam and a head, with its text above.
// Retail 0X22A908-0X22B040: one source file, its end from the constructor list (config/us/whole_files.tsv).
#include "slotheaps.h"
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
#include "beacon.h"

#define STATIC_INIT_PRIORITY 0xFFFF // the priority of a static constructor that names none
#define TEXT_BACK_COLOR 0x80603030 // RGBA words, alpha in the top byte
#define TEXT_COLOR 0xFFC0C0C0

extern "C" void RenderSoSelf(SO *);

extern "C" int FGadgetAcquired(int);

struct JOB;
extern "C" s32 FEndTaskComplete(struct JOB *pjob);

extern "C" void UpdateBeaconHeight(BEACON *);

struct LO;
extern "C" s128 PosLoWorld(LO *plo);

extern "C" MATRIX4 *PmatLoWorld(LO *plo);

extern "C" void FindClosestPointOnSegment(QW, QW, QW, QW *, float *, float *);

extern "C" VECTOR *__as__6VECTORG9VU_VECTOR(VECTOR *, QW);

struct LO;
extern "C" void ApplyLoWorldMatrix(LO *lo, MATRIX4 *world, float uAlpha, float uAlphaOther);

struct LO;
extern "C" void OrientLoAlongSegment(LO *plo, QW posA, QW posB, float width, float g);

extern "C" char *PchzStringFromId(SW *, int);

extern "C" void bevy_camera_cm_screen_px_ps2(QW pos, float scale, char *pchz, RGBA *backColor, RGBA *textColor);

extern "C" SW g_sw;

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
    RenderSoSelf(beacon);
    float fadeTime = Max(g_sw.field_0x4750 + D_002C4494, g_sw.tL3 + D_002C4498);
    float glow = LimitUnit(EvaluateClq(&D_002C44A0, g_2dded0.t - fadeTime));
    fadeTime = g_sw.field_0x4750 + D_002C449C;
    float textAlpha = LimitUnit(EvaluateClq(&D_002C44B0, g_2dded0.t - fadeTime));
    switch (beacon->kind) {
    case BEACON_KIND_NO_JOB:
        if (g_sw.pjobCurrent)
            glow = textAlpha = 0.0f;
        break;
    case BEACON_KIND_ALL_CLUES:
        if (g_sw.cclueFound < g_sw.cclueMax || g_sw.pjobCurrent ||
            (beacon->gadget != -1 && FGadgetAcquired(beacon->gadget)) || (beacon->job && !FEndTaskComplete(beacon->job)))
            glow = textAlpha = 0.0f;
        break;
    case BEACON_KIND_JOB:
        if (!g_sw.pjobCurrent)
            glow = textAlpha = 0.0f;
        break;
    }
    if (glow != 0.0f) {
        UpdateBeaconHeight(beacon);
        QW cameraPosition = g_cm.mat.row[3];
        QW pos = PosLoWorld(beacon->target);
        QW topPosition = ScaleAddX(pos, g_2a2dc0, VectorHolderFromMemory(beacon->height).m_q);
        float distance;
        FindClosestPointOnSegment(cameraPosition, pos, topPosition, 0, 0, &distance);
        float scale = GLimitLm(&D_002C44D0, EvaluateClq(&D_002C44C0, distance));
        QW headPosition = ScaleAddX(topPosition, g_2a2dc0, VectorHolderFromFloat(scale * D_002C44D8).m_q);
        MATRIX4 mat;
        if (beacon->head) {
            MATRIX3Q scaledRotation;
            ScaleMatrix3(&scaledRotation, (MATRIX3Q *)PmatLoWorld(beacon->head), VectorHolderFromFloat(scale).m_q);
            MATRIX4 *pmat = &mat; // pmat and mat are the same matrix
            __as__6VECTORG9VU_VECTOR((VECTOR *)&pmat->row[3], headPosition);
            pmat->row[0] = scaledRotation.row[0];
            pmat->row[1] = scaledRotation.row[1];
            pmat->row[2] = scaledRotation.row[2];
            mat.mat[2][3] = 0.0f;
            mat.mat[1][3] = 0.0f;
            mat.mat[0][3] = 0.0f;
            pmat->mat[3][3] = 1.0f;
            ApplyLoWorldMatrix(beacon->head, &mat, glow, glow);
        }
        if (beacon->beam)
            OrientLoAlongSegment(beacon->beam, pos, headPosition, scale, glow);
        if (beacon->base) {
            MATRIX3Q scaledRotation;
            ScaleMatrix3(&scaledRotation, (MATRIX3Q *)PmatLoWorld(beacon->base), VectorHolderFromFloat(scale).m_q);
            MATRIX4 *pmat = &mat;
            __as__6VECTORG9VU_VECTOR((VECTOR *)&pmat->row[3], pos);
            pmat->row[0] = scaledRotation.row[0];
            pmat->row[1] = scaledRotation.row[1];
            pmat->row[2] = scaledRotation.row[2];
            mat.mat[2][3] = 0.0f;
            mat.mat[1][3] = 0.0f;
            mat.mat[0][3] = 0.0f;
            pmat->mat[3][3] = 1.0f;
            ApplyLoWorldMatrix(beacon->base, &mat, glow, glow);
        }
        if (textAlpha > 0.0f && beacon->source && beacon->source->text && beacon->source->text->stringId != -1) {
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
            bevy_camera_cm_screen_px_ps2(textPosition, scale, PchzStringFromId(&g_sw, beacon->source->text->stringId), &backColorCopy, &textColorCopy);
        }
    }
}

extern s32 g_cinitSlotheapPair;
extern s32 g_cinitSlotheapVarb;
extern s32 g_cinitSlotheapFrame;
extern s32 g_cinitSlotheapProc;
extern s32 g_cinitSlotheapSidebag;
extern s32 g_cinitSlotheapMethod;

// The static initializer: counts this module in as a user of each script node heap; the first user creates the heap.
void func_0022AEE8(s32 initialize, s32 priority) {
    if ((priority == STATIC_INIT_PRIORITY) && (initialize != 0)) {
        if (++g_cinitSlotheapPair == 1) {
            CreateSlotheapSwAlign(&g_slotheapPair, PAIR_SIZE, 0x2000, 0x10);
        }
        if (++g_cinitSlotheapVarb == 1) {
            CreateSlotheapSwAlign(&g_slotheapVarb, VARB_SIZE, 0x800, 0x10);
        }
        if (++g_cinitSlotheapFrame == 1) {
            CreateSlotheapSwAlign(&g_slotheapFrame, FRAME_SIZE, 0x200, 0x10);
        }
        if (++g_cinitSlotheapProc == 1) {
            CreateSlotheapSwAlign(&g_slotheapProc, PROC_SIZE, 0x800, 0x10);
        }
        if (++g_cinitSlotheapSidebag == 1) {
            CreateSlotheapSwAlign(&g_slotheapSidebag, SIDEBAG_SIZE, 0xC8, 0x10);
        }
        if (++g_cinitSlotheapMethod == 1) {
            CreateSlotheapSwAlign(&g_slotheapMethod, METHOD_SIZE, 0x100, 0x10);
        }
    }
}

extern "C" void func_0022B020(void) {
    func_0022AEE8(1, STATIC_INIT_PRIORITY);
}
