// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
#include "clock.h"
#include "ps2inline.h"
#include "vu0inline.h"
#include "goals.h"
#include "lm.h"
#include "murray.h"
extern "C" {
void func_001EEF98(GOALPARTNERATTACK *);
int FIsLoInWorld(LO *);
struct LO;
s128 PosLoWorld(LO *plo);
QW *PmatLoWorld(LO *);
void func_00146158(struct GOALPARTNERATTACK *pgoal, s32 state);
}
extern QW g_2a2da0;
extern float D_002BD344;
extern LM D_002BD348;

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

extern "C" void func_00145DB0(GOALPARTNERATTACK *pgoal)
{
    func_001EEF98(pgoal);
    if (pgoal->state == GOALPARTNERATTACKSTATE_Nil)
        return;
    if (((JT *)pgoal->pstep)->zapState != -1 || !FIsLoInWorld(pgoal->ploTarget) || ((JT *)pgoal->ploTarget)->field_0x330 != 0) {
        func_00146158(pgoal, GOALPARTNERATTACKSTATE_Nil);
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
            if (distance < D_002BD344) {
                if (0.8f < LaneX(DotProduct(*PmatLoWorld((LO *)pgoal->pstep), dir.q)))
                    func_00146158(pgoal, GOALPARTNERATTACKSTATE_Attack);
            } else if (D_002BD348.gMax < distance) {
                func_00146158(pgoal, GOALPARTNERATTACKSTATE_Approach);
            }
            break;
        case GOALPARTNERATTACKSTATE_Approach:
            if (distance < D_002BD348.gMin)
                func_00146158(pgoal, GOALPARTNERATTACKSTATE_Face);
            break;
        case GOALPARTNERATTACKSTATE_Attack:
            if (((MURRAY *)pgoal->pstep)->field_0x1810 == -1 && g_2dded0.t - pgoal->tState > 0.1f)
                func_00146158(pgoal, GOALPARTNERATTACKSTATE_Nil);
            break;
        }
    } while (pgoal->state != state);
}
