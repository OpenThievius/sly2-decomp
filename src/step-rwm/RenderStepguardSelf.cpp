// SPDX-License-Identifier: GPL-3.0-or-later
#include "types.h"
#include "sly2.h"
#include "ps2inline.h"
#include "vu0inline.h"
#include "clock.h"
#include "cm.h"
#include "lm.h"
#include "stepguard.h"
#include "xf.h"
#include "clq.h"
#include "so.h"
struct STEPGUARDSCALE { CLQ curve; float unknown_0xC; LM lm; };
#ifdef __mips__
extern "C" STEPGUARDSCALE B_003E1A60;
#else
/* the world's field, by name where the host layout differs */
#include "sw.h"
extern "C" SW B_003DD490;
#define B_003E1A60 (*(STEPGUARDSCALE *)B_003DD490.field_0x45D0)
#endif
extern "C" float D_002C3D4C;
extern "C" CLQ D_002C3D50;
extern "C" LM D_002C3D60;
extern "C" LM g_2bbb60;
extern "C" int FActiveCplcy(void *);
extern "C" void RenderGlobset(void *, void *, float, float, void *);
struct LO;
extern "C" s128 PosLoWorld(LO *plo);
extern "C" QW *__as__6VECTORG9VU_VECTOR(QW *self, QW value);
extern "C" MATRIX4 InvertMatrix4Affine(const MATRIX4 *);
extern "C" MATRIX4 MultiplyMatrix4(const MATRIX4 &, const MATRIX4 &) asm("__ml__FRC7MATRIX4T0");
extern "C" float sinf(float);
static inline float Quadratic(CLQ *pcoeffs, float u)
{
    return pcoeffs->g0 + u * (pcoeffs->g1 + u * pcoeffs->g2);
}
static inline float GLimitLm(LM *plm, float g)
{
    float lo = plm->gMin;
    float hi = plm->gMax;
    if (g < lo)
        g = lo;
    else if (hi < g)
        g = hi;
    return g;
}
static inline float GLerpLm(LM *plm, float u)
{
    return (1.0f - u) * plm->gMin + u * plm->gMax;
}
extern "C" void RenderStepguardSelf(STEPGUARD *pstepguard)
{
    CM *pcm = &B_002DDF40;
    if ((pstepguard->grfoBytes.grfzon & pcm->field_0x14) == 0)
        return;
    func_001F3C10(pstepguard);
    if (!FActiveCplcy(&pcm->cptn)) {
        RenderGlobset(&pstepguard->globset, 0, pstepguard->uFade, pstepguard->uFade, pstepguard->field_0x134);
        return;
    }
    MATRIX4 matScale;
    memset(&matScale, 0, sizeof(matScale));
    matScale.mat[3][3] = 1.0f;
    matScale.mat[2][2] = 1.0f;
    matScale.mat[1][1] = 1.0f;
    matScale.mat[0][0] = 1.0f;
    float sCamera = LaneX(SqrtX(SquaredLength(VectorSub(PosLoWorld(pstepguard), pcm->mat.row[3]))));
    float scale = GLimitLm(&B_003E1A60.lm, Quadratic(&B_003E1A60.curve, sCamera));
    float scaleXy = scale;
    float scaleZ = scale;
    const float dtWobble = 0.85f;
    float dt = g_2dded0.t - pstepguard->field_0x360;
    if (dt < dtWobble) {
        float uSine = (sinf(dt * D_002C3D4C) + 1.0f) * 0.5f;
        float wobble = GLerpLm(&D_002C3D60, uSine) * GLimitLm(&g_2bbb60, Quadratic(&D_002C3D50, dt / dtWobble));
        scaleXy = 1.0f - wobble;
        scaleZ = wobble + 1.0f;
    }
    matScale.mat[0][0] = scaleXy;
    matScale.mat[1][1] = scaleXy;
    matScale.mat[2][2] = scaleZ;
    VECTOR offset;
    offset.x = (1.0f - scaleXy) * pstepguard->vecLocal.x;
    offset.y = (1.0f - scaleXy) * pstepguard->vecLocal.y;
    offset.z = (1.0f - scaleZ) * pstepguard->vecLocal.z;
    __as__6VECTORG9VU_VECTOR(&matScale.row[3], *(QW *)&offset);
    matScale.mat[3][3] = 1.0f;
    MATRIX4 matWorld = pstepguard->pxfRoot->matWorld;
    MATRIX4 matDraw = MultiplyMatrix4(MultiplyMatrix4(matWorld, matScale), InvertMatrix4Affine(&matWorld));
    RenderGlobset(&pstepguard->globset, &matDraw, pstepguard->uFade, pstepguard->uFade, pstepguard->field_0x134);
}
