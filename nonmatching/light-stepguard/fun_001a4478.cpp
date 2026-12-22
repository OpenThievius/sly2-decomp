// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
#include "types.h"
#include "light.h"
#include "sw.h"
#include "cm.h"
#include "dmas.h"
#include "matrix3q.h"
#include "vu0inline.h"
#include "ps2inline.h"

struct LightGlow { QW pos; float base; float scale; };

struct LightWithGlow { char pad0[0x100]; LightGlow glow; };

struct LightDistance { float distance; LightWithGlow *plight; };

/* the render options block an SO points at (SO::field_0x134), as this function fills it: the packets of the lights and of the shadow */
struct RO {
    s32 field_0x0;
    /* 0x04 */ QW *ppos;           /* where the object is, in the space of the matrix given */
    u8 unknown_0x8[0x8];
    /* 0x10 */ f32 uLight;         /* 0: no lights */
    /* 0x14 */ s32 cqwLight;
    /* 0x18 */ u32 *pwLight;
    /* 0x1C */ f32 radiusShadow;   /* 0: no shadow */
    /* 0x20 */ f32 sShadow;        /* how far behind the object the shadow reaches */
    /* 0x24 */ u32 *pwShadow;
    /* 0x28 */ s32 cqwShadow;
    /* 0x2C */ u32 *pwShadowStart;
};

/* the shadow volume as VU1 reads it, five quadwords */
struct SHADOWBLOCK {
    MATRIX4 mat;
    /* 0x40 */ s32 fInside;        /* the camera is in the volume */
    /* 0x44 */ f32 uNear;
    u8 unknown_0x48[0x8];
};

/* one sphere of the chain func_001A4258 sweeps */
struct SPHERELINK {
    QW pos;
    /* 0x10 */ f32 radius;
};

extern "C" {
void FindSwLights(SW *, QW, int, LightDistance *);
int func_001A4258(QW, int, SPHERELINK *, float);
void GetNormalVectors__FP6VECTORN30(QW, QW, QW, QW *);
void *__as__6VECTORG9VU_VECTOR(void *, QW);
extern QW g_2a2da0;
extern QW g_2a2db0;
extern QW g_2a2dc0;
extern float g_2bfc90;
extern float g_2bfc94;
extern CM B_002DDF40;
extern DMAS g_2dea28;
extern int D_002BFC60[12];
}

// Copies cword words, four at a time. The do { } while (0) is the statement-macro form: its loop note is a scheduling
// barrier in GCC 2.95 that keeps the stores before the following increments, as in retail (same form as func_0023B728).
#define COPY_WORDS(pdest, psrc, cword) \
    do { \
        for (int iword = 0; iword < (cword); iword += 4) { \
            int word0 = (psrc)[0]; \
            int word1 = (psrc)[1]; \
            int word2 = (psrc)[2]; \
            int word3 = (psrc)[3]; \
            (pdest)[0] = word0; \
            (pdest)[1] = word1; \
            (pdest)[2] = word2; \
            (pdest)[3] = word3; \
            (psrc) += 4; \
            (pdest) += 4; \
        } \
    } while (0)

/* one light's three quadwords, unpacked to VU1's quadword iqw (func_001A4AD8's AppendBlock) */
static inline void AppendLightBlock(DMAS *pdmas, int iqw, const int *psource)
{
    *pdmas->pwCur = 0x6C03C000 | iqw;
    pdmas->pwCur = pdmas->pwCur + 1;
    u32 *pdest = pdmas->pwCur;
    const int *psrc = psource;
    COPY_WORDS(pdest, psrc, 12);
    pdmas->pwCur += 12;
}

/* pads the packet with zero words until it ends cb bytes past a quadword */
static inline void AlignPacket(DMAS *pdmas, int cb)
{
    while (((int)pdmas->pwCur & 0xF) != cb) {
        *pdmas->pwCur = 0;
        pdmas->pwCur = pdmas->pwCur + 1;
    }
}

static inline QW AddScaled(QW start, const QW &direction, float scale)
{
    return ScaleAddX(start, direction, VectorHolderFromFloat(scale).m_q);
}

static inline QW AddScaledScaleFirst(QW start, const QW &direction, float scale)
{
    return ScaleAddXScaleFirst(start, direction, VectorHolderFromFloat(scale).m_q);
}

static inline void ClearShadow(RO *pro)
{
    pro->cqwShadow = 0;
    pro->pwShadowStart = 0;
    pro->pwShadow = 0;
}

/* builds the packets of the four strongest lights on an object and of the shadow it casts away from them */
extern "C" void func_001A4478(SW *psw, MATRIX4 *pmat, RO *pro)
{
    LightDistance aldist[4];
    QW pos = *pro->ppos;
    if (pmat != 0)
        pos = TransformPoint(pos, pmat->row[0], pmat->row[1], pmat->row[2], pmat->row[3]);
    FindSwLights(psw, pos, 4, aldist);

    if (pro->uLight == 0.0f) {
        pro->cqwLight = 0;
        pro->pwLight = 0;
    } else {
        int iblock = 0;
        pro->pwLight = g_2dea28.pwCur;
        for (u32 ilight = 0; ilight < 4; ilight++) {
            LIGHT *plight = (LIGHT *)aldist[ilight].plight;
            if (plight == 0)
                break;
            AppendLightBlock(&g_2dea28, iblock * 3 + 0x15, plight->block);
            iblock++;
        }
        for (; iblock < 4; iblock++)
            AppendLightBlock(&g_2dea28, iblock * 3 + 0x15, D_002BFC60);
        AlignPacket(&g_2dea28, 0);
        pro->cqwLight = ((char *)g_2dea28.pwCur - (char *)pro->pwLight) >> 4;
    }

    if (pro->radiusShadow == 0.0f) {
        ClearShadow(pro);
        return;
    }
    float total = 0.0f;
    QW sum = VectorZero();
    for (u32 ilight = 0; ilight < 4; ilight++) {
        LIGHT *plight = (LIGHT *)aldist[ilight].plight;
        if (plight == 0)
            break;
        if (plight->field_0x158 == 0)
            continue;
        switch (plight->mode) {
        case 1: {
            float weight = aldist[ilight].distance;
            total += weight;
            QW scale = VectorHolderFromFloat(weight).m_q;
            sum = ScaleAddX(sum, plight->PmatWorld()->row[3], scale);
            break;
        }
        case 0: {
            float weight = aldist[ilight].distance;
            total += weight;
            sum = ScaleAddX(sum, AddScaledScaleFirst(pos, plight->field_0xA0, -g_2bfc90), VectorHolderFromFloat(weight).m_q);
            break;
        }
        }
    }
    if (total == 0.0f) {
        ClearShadow(pro);
        return;
    }
    QW posLight = ScaleByReciprocalX(sum, VectorHolderFromFloat(total).m_q);
    QW dir = VectorSub(pos, posLight);
    float dist = LaneX(SqrtX(SquaredLength(dir)));
    float distMin = g_2bfc94 * pro->radiusShadow;
    if (dist < distMin) {
        if (dist < 1.0f)
            dir = g_2a2dc0;
        else
            dir = ScaleByReciprocalX(dir, VectorHolderFromFloat(dist).m_q);
        posLight = ScaleAddX(pos, dir, VectorHolderFromFloat(-distMin).m_q);
        dist = distMin;
    } else {
        dir = ScaleByReciprocalX(dir, VectorHolderFromFloat(dist).m_q);
    }
    float distFar = dist + pro->sShadow;
    MATRIX3Q basis;
    GetNormalVectors__FP6VECTORN30(dir, g_2a2db0, g_2a2da0, basis.row);
    basis.row[2] = VectorScaleX(dir, VectorHolderFromFloat(distFar).m_q);
    SHADOWBLOCK block;
    int *pwBlock = (int *)&block;
    MATRIX4 *pmatShadow = (MATRIX4 *)pwBlock;
    __as__6VECTORG9VU_VECTOR(&pmatShadow->row[3], posLight);
    *(MATRIX3Q *)pmatShadow = basis;
    block.mat.mat[2][3] = 0.0f;
    block.mat.mat[1][3] = 0.0f;
    block.mat.mat[0][3] = 0.0f;
    pmatShadow->mat[3][3] = 1.0f;
    block.uNear = dist / distFar;
    SPHERELINK alink[3];
    alink[0].pos = pos;
    alink[0].radius = pro->radiusShadow;
    alink[1].pos = VectorAdd(posLight, basis.row[2]);
    alink[1].radius = pro->radiusShadow * distFar / dist;
    alink[2].pos = AddScaled(posLight, basis.row[2], 1.5f);
    alink[2].radius = 0.0f;
    block.fInside = func_001A4258(B_002DDF40.mat.row[3], 3, alink, B_002DDF40.sRadiusNearClip);
    u32 *pwStart = g_2dea28.pwCur;
    pro->pwShadowStart = pwStart;
    pro->pwShadow = pwStart + 4;
    AlignPacket(&g_2dea28, 0xC);
    DMAS *pdmas = &g_2dea28;
    *pdmas->pwCur = 0x6C05C00E;
    pdmas->pwCur = pdmas->pwCur + 1;
    u32 *pwDest = pdmas->pwCur;
    COPY_WORDS(pwDest, pwBlock, 20);
    pdmas->pwCur += 20;
    pro->cqwShadow = ((char *)g_2dea28.pwCur - (char *)pro->pwShadowStart) >> 4;
}
