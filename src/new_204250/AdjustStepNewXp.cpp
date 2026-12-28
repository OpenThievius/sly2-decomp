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
void AdjustSoNewXp(struct SO *pso, struct XP *pxp, int ixpd);
void PxpAdd(SW *, GEOM *, GEOM *, QW, QW, float, int, int, int, XP **);
extern float D_002C3C60[];
extern float D_002C3C90;
extern QW g_2a2da0;
extern SW g_sw;
}

#define STEP_WALKABLE_Z 0.7f /* the least normal z of a face that can be walked on */
/* the accelerations that bound what a ground contact does to the step; times its mass, the bounds of the contact's force */
#define STEP_GROUND_PUSH_ACCELERATION 9000.0f
#define STEP_GROUND_PULL_ACCELERATION -4500.0f

static inline void NormalizeOrFallback(QW *presult, QW *pvector, QW fallback)
{
    QW vector = *pvector;
    QW unit = SqrtX(SquaredLength(vector));
    if (LaneX(unit) < 0.0001f)
        unit = fallback;
    else
        unit = ScaleByReciprocalX(vector, unit);
    *presult = unit;
}

/* the point at a distance from origin along a direction */
static inline QW PointAlong(const QW &origin, QW direction, float distance)
{
    QW start = origin;
    return ScaleAddX(start, direction, VectorHolderFromFloat(distance).m_q);
}

extern "C" void AdjustStepNewXp(STEP *pstep, XP *pxp, int iside)
{
    AdjustSoNewXp(pstep, pxp, iside);
    pxp->friction = 0.0f;
    pxp->bounce = 0.0f;
    if (pxp->kind == 0xE) {
        if (pxp->vecNormal.z > STEP_WALKABLE_Z) {
            pxp->friction = D_002C3C90;
            pxp->s = pstep->pphys->field_0xD0 * STEP_GROUND_PULL_ACCELERATION;
            *(f32 *)&pxp->field_0xA4 = pstep->pphys->field_0xD0 * STEP_GROUND_PUSH_ACCELERATION;
        } else {
            *(f32 *)&pxp->field_0xA4 = pstep->pphys->field_0xD0 * STEP_GROUND_PUSH_ACCELERATION;
        }
        return;
    }
    if (pxp->kind == 3 || (iside == 1 && (pxp->kind == 1 || pxp->kind == 4 || pxp->kind == 5 || pxp->kind == 6))) {
        float sign = D_002C3C60[iside];
        if (sign * pxp->vecNormal.z > 0.0f) {
            VECTOR direction, delta, point;
            *(QW *)&direction = VectorScaleX(pxp->normal, VectorHolderFromFloat(sign).m_q);
            direction.z = 0.0f;
            NormalizeOrFallback((QW *)&direction, (QW *)&direction, g_2a2da0);
            *(QW *)&delta = VectorSubByReference(pxp->axpd[iside].pos, pxp->axpd[1 - iside].pos);
            float distance = LaneXInGeneralRegister(DotProduct(*(QW *)&delta, *(QW *)&direction));
            *(QW *)&point = PointAlong(pxp->axpd[1 - iside].pos, *(QW *)&direction, distance);
            PxpAdd(&g_sw, pstep->pgeomHull, pxp->axpd[1 - iside].pgeom, *(QW *)&point, *(QW *)&direction, distance, 0xA, 0, 0, &pxp->pxpNext);
        }
    }
}
