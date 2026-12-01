// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
#include "ps2inline.h"
#include "vu0inline.h"
#include "step.h"
#include "sw.h"
#include "so.h"
#include "phys.h"
#include "geom.h"
#include "xp.h"

extern "C" {
void func_001F4FB0(STEP *, XP *, int);
void PxpAdd(SW *, GEOM *, GEOM *, QW, QW, int, int, int, float, XP **);
extern float D_002C3C60[];
extern float D_002C3C90;
extern QW g_2a2da0;
extern SW B_003DD490;
}

extern "C" void AdjustStepNewXp(STEP *pstep, XP *pxp, int iside)
{
    func_001F4FB0(pstep, pxp, iside);
    pxp->friction = 0.0f;
    pxp->bounce = 0.0f;
    if (pxp->kind == 0xE) {
        if (0.7f < pxp->vecNormal.z) {
            pxp->friction = D_002C3C90;
            pxp->s = pstep->pphys->field_0xD0 * -4500.0f;
            *(f32 *)&pxp->field_0xA4 = pstep->pphys->field_0xD0 * 9000.0f;
        } else {
            *(f32 *)&pxp->field_0xA4 = pstep->pphys->field_0xD0 * 9000.0f;
        }
        return;
    }
    if (pxp->kind == 3 || (iside == 1 && (pxp->kind == iside || pxp->kind == 4 || pxp->kind == 5 || pxp->kind == 6))) {
        float sign = D_002C3C60[iside];
        if (sign * pxp->vecNormal.z > 0.0f) {
            VECTOR direction, delta, point;
            VectorHolder scale = VectorHolderFromFloat(sign);
            *(QW *)&direction = VectorScaleX(pxp->normal, scale.m_q);
            direction.z = 0.0f;
            QW fallback = g_2a2da0;
            QW length = SqrtX(SquaredLength(*(QW *)&direction));
            if (LaneX(length) < 0.0001f)
                length = fallback;
            else
                length = ScaleByReciprocalX(*(QW *)&direction, length);
            *(QW *)&direction = length;
            XPD *pxpdThis = &pxp->axpd[iside];
            XPD *pxpdOther = &pxp->axpd[1 - iside];
            QW difference = VectorSub(pxpdThis->pos, pxpdOther->pos);
            *(QW *)&delta = difference;
            u32 word = VectorWordX(DotProduct(difference, *(QW *)&direction));
            scale = VectorHolderFromWord(word);
            *(QW *)&point = ScaleAddX(pxpdOther->pos, *(QW *)&direction, scale.m_q);
            PxpAdd(&B_003DD490, pstep->pgeomHull, pxpdOther->pgeom, *(QW *)&point, *(QW *)&direction, 0xA, 0, 0, FloatFromWord(word), &pxp->pxpNext);
        }
    }
}
