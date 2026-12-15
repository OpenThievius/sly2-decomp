/* SPDX-License-Identifier: GPL-3.0-or-later */
#include "stepguard.h"
#include "cm.h"
#include "clock.h"
#include "xf.h"
#include "vu0inline.h"
#include "ps2inline.h"
extern "C" {
extern f32 B_FLT_003E1A60[6];
extern f32 D_FLT_002C3D4C;
extern f32 D_FLT_002C3D50[3];
extern f32 D_FLT_002C3D60[2];
extern f32 g_2bbb60[2];
void func_001F3C10(SO *);
int FActiveCplcy(CPTN *);
void RenderGlobset(GLOBSET *, MATRIX4 *, RO *, f32, f32);
QW PosLoWorld(LO *);
QW *__as__6VECTORG9VU_VECTOR(QW *, QW);
void InvertMatrix4Affine(MATRIX4 *, const MATRIX4 *);
f32 sinf(f32);
}
MATRIX4 operator*(const MATRIX4 &, const MATRIX4 &);
void RenderStepguardSelf(STEPGUARD *pguard)
{
    CM *pcam = &B_002DDF40;
    if ((((u8 *)&pguard->grfo)[5] & pcam->field_0x14) == 0)
        return;
    func_001F3C10(pguard);
    if (!FActiveCplcy(&pcam->cptn)) {
        RenderGlobset(&pguard->globset, 0, pguard->field_0x134, pguard->uFade, pguard->uFade);
        return;
    }
    MATRIX4 scale;
    memset(&scale, 0, sizeof(scale));
    scale.mat[0][0] = 1.0f;
    scale.mat[1][1] = 1.0f;
    scale.mat[2][2] = 1.0f;
    scale.mat[3][3] = 1.0f;
    QW pos = PosLoWorld(pguard);
    float distance = LaneX(SqrtX(SquaredLength(VectorSub(pos, pcam->mat.row[3]))));
    float size = B_FLT_003E1A60[0] + distance * (B_FLT_003E1A60[1] + distance * B_FLT_003E1A60[2]);
    if (size < B_FLT_003E1A60[4])
        size = B_FLT_003E1A60[4];
    else if (B_FLT_003E1A60[5] < size)
        size = B_FLT_003E1A60[5];
    float xy = size;
    float z = size;
    float dt = g_2dded0.t - pguard->field_0x360;
    if (dt < 0.85f) {
        float wave = (sinf(dt * D_FLT_002C3D4C) + 1.0f) * 0.5f;
        float t = dt * 1.1764705f;
        float env = D_FLT_002C3D50[0] + t * (D_FLT_002C3D50[1] + t * D_FLT_002C3D50[2]);
        if (env < g_2bbb60[0])
            env = g_2bbb60[0];
        else if (g_2bbb60[1] < env)
            env = g_2bbb60[1];
        float wobble = ((1.0f - wave) * D_FLT_002C3D60[0] + wave * D_FLT_002C3D60[1]) * env;
        xy = 1.0f - wobble;
        z = wobble + 1.0f;
    }
    scale.mat[0][0] = xy;
    scale.mat[1][1] = xy;
    scale.mat[2][2] = z;
    VECTOR v;
    v.x = (1.0f - xy) * pguard->vecLocal.x;
    v.y = (1.0f - xy) * pguard->vecLocal.y;
    v.z = (1.0f - z) * pguard->vecLocal.z;
    __as__6VECTORG9VU_VECTOR(&scale.row[3], *(QW *)&v);
    scale.mat[3][3] = 1.0f;
    MATRIX4 world = pguard->pxfRoot->matWorld;
    MATRIX4 scaled = world * scale;
    MATRIX4 inverse;
    InvertMatrix4Affine(&inverse, &world);
    MATRIX4 draw = scaled * inverse;
    RenderGlobset(&pguard->globset, &draw, pguard->field_0x134, pguard->uFade, pguard->uFade);
}
