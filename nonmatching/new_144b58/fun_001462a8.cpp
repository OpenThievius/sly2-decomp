// SPDX-License-Identifier: GPL-3.0-or-later
#include "goals.h"
#include "bentley.h"
#include "clock.h"
#include "ps2inline.h"
#include "vu0inline.h"
extern "C" {
void func_001EEF98(GOAL *);
void func_00146650(GOALPARTNERATTACK *, int);
int FIsLoInWorld(LO *);
QW PosLoWorld(LO *);
MATRIX4 *PmatLoWorld(LO *);
extern float D_002BD350, D_002BD358[2];
extern QW g_2a2da0;
}
extern "C" void func_001462A8(GOALPARTNERATTACK *goal)
{
    func_001EEF98(goal);
    if (goal->state != -1) {
        if (((JT *)goal->pstep)->zapState != -1 || !FIsLoInWorld(goal->ploTarget) || ((JT *)goal->ploTarget)->field_0x330) {
            func_00146650(goal, -1);
        } else {
            QW targetPos = PosLoWorld(goal->ploTarget);
            QW actorPos = PosLoWorld(goal->pstep);
            union { QW q; float lane[4]; } delta;
            delta.q = VectorSub(targetPos, actorPos);
            delta.lane[2] = 0.0f;
            QW length = SqrtX(SquaredLength(delta.q));
            float distance = LaneX(length);
            QW direction;
            if (distance < 0.0001f)
                direction = g_2a2da0;
            else
                direction = ScaleByReciprocalX(delta.q, length);
            int state;
            do {
                state = goal->state;
                switch (state) {
                case 0:
                    if (distance < D_002BD350) {
                        QW forward = PmatLoWorld(goal->pstep)->row[0];
                        if (LaneX(DotProduct(forward, direction)) > 0.8f)
                            func_00146650(goal, 2);
                    } else if (D_002BD358[1] < distance) {
                        func_00146650(goal, 1);
                    }
                    break;
                case 1:
                    if (distance < D_002BD358[0])
                        func_00146650(goal, 0);
                    break;
                case 2:
                    if (((BENTLEY *)goal->pstep)->lookrig.state == -1 && g_2dded0.t - goal->tState > 0.1f)
                        func_00146650(goal, -1);
                    break;
                }
            } while (goal->state != state);
        }
    }
}
