/* SPDX-License-Identifier: GPL-3.0-or-later */
#include "carrypart.h"
#include "soview.h"

s32 IMax(s32 a, s32 b);
struct LO *PsoFromLo(struct LO *plo);

s32 Carry_NIgnoreIntersection(struct CARRYPART *pcarry, struct SOVIEW *psoOther, s32 value) {
    struct SOVIEW *pso;

    if (pcarry->state == 1 && (pso = PsoFromLo(pcarry->plo)) != 0) {
        if (pso->poxa != 0 && psoOther->poxa == pso->poxa)
            value = IMax(value, 3);
    }
    return value;
}
