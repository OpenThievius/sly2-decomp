#include "sly2.h"
#include "clock.h"
#include "ps2inline.h"
#include "vu0inline.h"
#include "goal.h"
#include "sly.h"
#include "vectorquad.h"
#include "goals.h"
#include "stepguard.h"
extern "C" {
void func_001EEF98(void *);
int FIsLoInWorld(void *);
QW PosLoWorld(void *);
QW *PmatLoWorld(void *);
float GRandInRange(float, float);
void func_00146E18(GOALPARTNERATTACK *, int);
}
extern QW g_2a2da0;
extern float D_002BD360[];
extern float D_002BD368;
extern float D_002BD36C;
extern float D_002BD370;
extern "C" void func_001467A0(GOALPARTNERATTACK *pgoal)
{
    func_001EEF98(pgoal);
    if (pgoal->state == -1)
        return;
    if (((JT *)pgoal->pstep)->zapState != -1 || !FIsLoInWorld(pgoal->ploTarget) || ((STEPGUARD *)pgoal->ploTarget)->field_0x330 != 0) {
        func_00146E18(pgoal, -1);
        return;
    }
    QW target = PosLoWorld(pgoal->ploTarget);
    QW self = PosLoWorld(pgoal->pstep);
    QW *pdefault = &g_2a2da0;
    VECTORQUAD dir;
    dir.q = VectorSub(target, self);
    dir.v.z = 0.0f;
    QW flat = dir.q;
    QW lengthq = SqrtX(SquaredLength(flat));
    if (LaneX(lengthq) < 0.0001f)
        dir.q = *pdefault;
    else
        dir.q = ScaleByReciprocalX(flat, lengthq);
    float distance = LaneXMoved(lengthq);
    int state;
    do {
        state = pgoal->state;
        switch ((unsigned int)state) {
        case 0:
            if (distance < D_002BD360[0]) {
                if (0.8f < LaneX(DotProduct(*PmatLoWorld(pgoal->pstep), dir.q))) {
                    if (GRandInRange(0.0f, 1.0f) < 0.3f)
                        func_00146E18(pgoal, 3);
                    else
                        func_00146E18(pgoal, 2);
                }
            } else if (D_002BD36C < distance) {
                func_00146E18(pgoal, 1);
            }
            break;
        case 1:
            if (distance < D_002BD368)
                func_00146E18(pgoal, 0);
            break;
        case 2:
            if (((SLY *)pgoal->pstep)->jtcs == -1 && g_2dded0.t - pgoal->tState > 0.1f)
                func_00146E18(pgoal, -1);
            break;
        case 3:
            if (g_2dded0.t - pgoal->tState > 0.1f) {
                JT *pstep = (JT *)pgoal->pstep;
                if (pstep->jmpState != -1) {
                    if (pstep->jmpState == 1) {
                        if (D_002BD370 < g_2dded0.t - pstep->tJmpState)
                            func_00146E18(pgoal, 4);
                    }
                } else {
                    func_00146E18(pgoal, -1);
                }
            }
            break;
        case 4:
            if (g_2dded0.t - pgoal->tState > 0.1f && ((SLY *)pgoal->pstep)->jts != 0xD)
                func_00146E18(pgoal, -1);
            break;
        }
    } while (pgoal->state != state);
}
