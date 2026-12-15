/* SPDX-License-Identifier: GPL-3.0-or-later */
#include "sly2.h"
#include "carrythrow.h"
#include "cm.h"
#include "vu0inline.h"
#include "ps2inline.h"
extern "C" {
extern float g_2c4108;
extern u32 g_2c410c;
extern QW g_2a2dd0;
extern MATRIX4 g_2ddfa0;
void func_00220388(CARRYTHROW *carry, CPDEFI *camera)
{
    union VU_SCALE { QW q; VECTOR v; } scale;
    float back = g_2c4108;
    scale.q = VectorFromFloat(back);
    camera->pos = ScaleAddX(camera->pos, g_2ddfa0.row[1], scale.q);
    if (carry->state < 7) {
        if (carry->state >= 4) {
            VectorHolder negativeOne = VectorHolderFromFloat(-1.0f);
            VectorHolder backward = VectorHolderFromFloat(-back);
            scale.q = ScaleAddTwoX(carry->cameraAnchor.q, camera->pos, negativeOne.m_q,
                                   g_2ddfa0.row[1], backward.m_q);
            scale.v.z = 0.0f;
            VectorHolder reach = VectorHolderFromWord(g_2c410c);
            QW length = SqrtX(SquaredLength(scale.q));
            QW direction;
            if (LaneX(length) < 0.0001f)
                direction = g_2a2dd0;
            else
                direction = ScaleByReciprocalX(scale.q, length);
            camera->vel = VectorScaleX(direction, reach.m_q);
        }
    }
}
}
