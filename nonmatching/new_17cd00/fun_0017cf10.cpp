#include "sly2.h"
#include "goal.h"
struct SMP { float a, b, c, d; };
struct PIPE;
struct CRV;
struct JT;
struct MATRIX3;
struct OWN2 { char pad[0x198]; float speed; char pad1[0xF84 - 0x19C]; CRV *crv; float s; int fRev; };
struct GOAL_17CF10 : GOAL {
    int state;
    int pad34;
    float zTarget;
    float vel;
};
extern "C" void func_001EEF98(GOAL_17CF10 *);
extern "C" int func_0017D188(GOAL_17CF10 *);
extern "C" void func_0017D058(GOAL_17CF10 *, int);
extern "C" float SWrapCrv(CRV *, float);
extern "C" void GetJtPipeGoalMat__FP2JTP4PIPEfP7MATRIX3(CRV *, int, void *, float);
float GSmooth(float, float, float, SMP *, float *);
extern float g_2dded0[];
extern float g_2dfb7c;
extern "C" void func_0017CF10(GOAL_17CF10 *goal)
{
    func_001EEF98(goal);
    int old;
    do {
        old = goal->state;
        if (old == 0) {
            if (func_0017D188(goal) != 0) {
                func_0017D058(goal, 1);
            } else {
                OWN2 *ownA = (OWN2 *)goal->pstep;
                ownA->fRev = ownA->s < goal->zTarget;
                OWN2 *ownB = (OWN2 *)goal->pstep;
                if (ownB->fRev != 0)
                    g_2dfb7c = -ownB->speed;
                else
                    g_2dfb7c = ownB->speed;
                SMP smp;
                smp.a = __builtin_fabsf(g_2dfb7c);
                smp.b = 0;
                smp.c = 0.1f;
                goal->vel = GSmooth(goal->vel, g_2dfb7c, g_2dded0[1], &smp, 0);
                OWN2 *ownC = (OWN2 *)goal->pstep;
                ((OWN2 *)goal->pstep)->s = SWrapCrv(ownC->crv, ownC->s + goal->vel * g_2dded0[1]);
            }
        }
    } while (goal->state != old);
    OWN2 *own = (OWN2 *)goal->pstep;
    GetJtPipeGoalMat__FP2JTP4PIPEfP7MATRIX3(own->crv, own->fRev, (char *)own + 0x1B0, own->s);
}
