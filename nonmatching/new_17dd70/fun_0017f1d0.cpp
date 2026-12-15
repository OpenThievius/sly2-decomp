/* SPDX-License-Identifier: GPL-3.0-or-later */
#include "sly2.h"
#include "mount.h"
#include "wkr.h"
#include "phys.h"
#include "ps2inline.h"
#include "vu0inline.h"

extern QW g_2a2da0;
extern QW g_2a2dc0;
extern "C" {
QW PosLoWorld(void *);
QW LimitVectorLength__FP6VECTORfT0(QW, float);
QW ApplyConstrLocal(void *, void *, QW);

int func_0017F1D0(MOUNT *mount, WKR *hit) {
    if (!(hit->flags & 8))
        return 0;
    mount->hp += hit->damage;
    if (mount->hp <= 0) {
        mount->Slot82(0);
        return 1;
    }
    if (mount->pphys && mount->pphys->ctForce != 3) {
        QW delta = VectorSub(PosLoWorld(mount), hit->pos);
        QW masked = VectorMultiplyXyz(delta, g_2a2dc0);
        VectorHolder direction;
        direction.m_q = VectorSub(delta, VectorScaleX(g_2a2dc0, SquaredLength(masked)));
        QW length = SqrtX(SquaredLength(direction.m_q));
        if (LaneX(length) < 0.0001f)
            direction.m_q = g_2a2da0;
        else
            direction.m_q = ScaleByReciprocalX(direction.m_q, length);
        const VECTOR *knock = (const VECTOR *)&mount->vecKnock;
        float damage = (float)-hit->damage;
        float force = knock->x + damage * (knock->y + damage * knock->z);
        if (force < *(const float *)&mount->field_0x1B0.bytes[0])
            force = *(const float *)&mount->field_0x1B0.bytes[0];
        else if (*(const float *)&mount->field_0x1B0.bytes[4] < force)
            force = *(const float *)&mount->field_0x1B0.bytes[4];
        QW velocity = mount->GetVelocityVec();
        QW impulse = ScaleAddX(velocity, direction.m_q, VectorHolderFromFloat(force).m_q);
        QW limited = LimitVectorLength__FP6VECTORfT0(impulse, *(const float *)&mount->field_0x1B0.bytes[4]);
        QW constrained = ApplyConstrLocal(&mount->pphys->cnstrForce, mount->pxfLinear, limited);
        mount->Slot35(constrained);
    }
    return 1;
}
}
