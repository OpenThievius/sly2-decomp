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
struct LO;
s32 FIsLoInWorld(LO *lo);
struct LO;
s128 PosLoWorld(LO *plo);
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
    if (pgoal->state == GOALPARTNERATTACKSTATE_Nil)
        return;
    if (((JT *)pgoal->pstep)->zapState != -1 || !FIsLoInWorld(pgoal->ploTarget) || ((STEPGUARD *)pgoal->ploTarget)->field_0x330 != 0) {
        func_00146E18(pgoal, GOALPARTNERATTACKSTATE_Nil);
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
        case GOALPARTNERATTACKSTATE_Face:
            if (distance < D_002BD360[0]) {
                if (0.8f < LaneX(DotProduct(*PmatLoWorld(pgoal->pstep), dir.q))) {
                    if (GRandInRange(0.0f, 1.0f) < 0.3f)
                        func_00146E18(pgoal, GOALPARTNERATTACKSTATE_Jump);
                    else
                        func_00146E18(pgoal, GOALPARTNERATTACKSTATE_Attack);
                }
            } else if (D_002BD36C < distance) {
                func_00146E18(pgoal, GOALPARTNERATTACKSTATE_Approach);
            }
            break;
        case GOALPARTNERATTACKSTATE_Approach:
            if (distance < D_002BD368)
                func_00146E18(pgoal, GOALPARTNERATTACKSTATE_Face);
            break;
        case GOALPARTNERATTACKSTATE_Attack:
            if (((SLY *)pgoal->pstep)->jtcs == -1 && g_2dded0.t - pgoal->tState > 0.1f)
                func_00146E18(pgoal, GOALPARTNERATTACKSTATE_Nil);
            break;
        case GOALPARTNERATTACKSTATE_Jump:
            if (g_2dded0.t - pgoal->tState > 0.1f) {
                JT *pjt = (JT *)pgoal->pstep;
                if (pjt->jmpState != -1) {
                    if (pjt->jmpState == 1) {
                        if (D_002BD370 < g_2dded0.t - pjt->tJmpState)
                            func_00146E18(pgoal, GOALPARTNERATTACKSTATE_JumpAttack);
                    }
                } else {
                    func_00146E18(pgoal, GOALPARTNERATTACKSTATE_Nil);
                }
            }
            break;
        case GOALPARTNERATTACKSTATE_JumpAttack:
            if (g_2dded0.t - pgoal->tState > 0.1f && ((SLY *)pgoal->pstep)->jts != 0xD)
                func_00146E18(pgoal, GOALPARTNERATTACKSTATE_Nil);
            break;
        }
    } while (pgoal->state != state);
}
