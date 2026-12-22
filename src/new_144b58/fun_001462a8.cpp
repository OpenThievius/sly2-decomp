// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
#include "clock.h"
#include "ps2inline.h"
#include "vu0inline.h"
#include "goals.h"
#include "lm.h"
#include "bentley.h"
extern "C" {
void func_001EEF98(GOALPARTNERATTACK *);
int FIsLoInWorld(LO *);
QW PosLoWorld(LO *);
QW *PmatLoWorld(LO *);
void func_00146650(GOALPARTNERATTACK *, int);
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

extern "C" void func_001462A8(GOALPARTNERATTACK *pgoal)
{
    func_001EEF98(pgoal);
    if (pgoal->state == -1)
        return;
    if (((JT *)pgoal->pstep)->zapState != -1 || !FIsLoInWorld(pgoal->ploTarget) || ((JT *)pgoal->ploTarget)->field_0x330 != 0) {
        func_00146650(pgoal, -1);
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
        case 0:
            if (distance < D_002BD350) {
                if (0.8f < LaneX(DotProduct(*PmatLoWorld((LO *)pgoal->pstep), dir.q)))
                    func_00146650(pgoal, 2);
            } else if (D_002BD358.gMax < distance) {
                func_00146650(pgoal, 1);
            }
            break;
        case 1:
            if (distance < D_002BD358.gMin)
                func_00146650(pgoal, 0);
            break;
        case 2:
            if (((BENTLEY *)pgoal->pstep)->lookrig.state == -1 && g_2dded0.t - pgoal->tState > 0.1f)
                func_00146650(pgoal, -1);
            break;
        }
    } while (pgoal->state != state);
}
