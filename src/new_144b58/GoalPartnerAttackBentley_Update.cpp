// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
#include "clock.h"
#include "ps2inline.h"
#include "vu0inline.h"
#include "goals.h"
#include "lm.h"
#include "bentley.h"
extern "C" {
int FIsLoInWorld(LO *);
struct LO;
s128 PosLoWorld(LO *plo);
MATRIX4 *PmatLoWorld(LO *plo);
void GoalPartnerAttackBentley_SetState(struct GOALPARTNERATTACK *pgoal, s32 state);
}
extern QW g_2a2da0;
extern float D_002BD350;
extern LM D_002BD358;

/* the unit vector of *pvector, or *pfallback when it is too short; returns the length */
static inline float NormalizeOrFallback(QW *presult, const QW *pvector, const QW *pfallback)
{
    QW vector = *pvector;
    QW length = SqrtX(SquaredLength(vector));
    if (LaneX(length) < 0.0001f)
        *presult = *pfallback;
    else
        *presult = ScaleByReciprocalX(vector, length);
    return LaneXMoved(length);
}

extern "C" void GoalPartnerAttackBentley_Update(GOALPARTNERATTACK *pgoal)
{
    Goal_Update(pgoal);
    if (pgoal->state == GOALPARTNERATTACKSTATE_Nil)
        return;
    if (((JT *)pgoal->pstep)->zapState != -1 || !FIsLoInWorld(pgoal->ploTarget) || ((JT *)pgoal->ploTarget)->field_0x330 != 0) {
        GoalPartnerAttackBentley_SetState(pgoal, GOALPARTNERATTACKSTATE_Nil);
        return;
    }
    QW target = PosLoWorld(pgoal->ploTarget);
    QW self = PosLoWorld((LO *)pgoal->pstep);
    VECTORQW dir;
    dir.q = VectorSub(target, self);
    dir.f[2] = 0.0f;
    float distance = NormalizeOrFallback(&dir.q, &dir.q, &g_2a2da0);
    int state;
    do {
        state = pgoal->state;
        switch (state) {
        case GOALPARTNERATTACKSTATE_Face:
            if (distance < D_002BD350) {
                if (0.8f < LaneX(DotProduct(*(QW *)PmatLoWorld((LO *)pgoal->pstep), dir.q)))
                    GoalPartnerAttackBentley_SetState(pgoal, GOALPARTNERATTACKSTATE_Attack);
            } else if (D_002BD358.gMax < distance) {
                GoalPartnerAttackBentley_SetState(pgoal, GOALPARTNERATTACKSTATE_Approach);
            }
            break;
        case GOALPARTNERATTACKSTATE_Approach:
            if (distance < D_002BD358.gMin)
                GoalPartnerAttackBentley_SetState(pgoal, GOALPARTNERATTACKSTATE_Face);
            break;
        case GOALPARTNERATTACKSTATE_Attack:
            if (((BENTLEY *)pgoal->pstep)->lookrig.state == -1 && g_2dded0.t - pgoal->tState > 0.1f)
                GoalPartnerAttackBentley_SetState(pgoal, GOALPARTNERATTACKSTATE_Nil);
            break;
        }
    } while (pgoal->state != state);
}
