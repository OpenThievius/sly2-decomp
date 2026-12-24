#include "sly2.h"
#include "stepguard.h"
extern "C" int func_001C1FA0(void *, STEPGUARD *, float);
struct ENT { char b[32]; };
struct HDR { char h[0x60]; ENT e[1]; };
#include "goal.h"
struct GOAL_17E5F0 : GOAL {
    HDR *base;
    int index;
};
int func_0017E5F0(GOAL_17E5F0 *pgoal){ return func_001C1FA0((char*)pgoal->base + 0x60 + (pgoal->index << 5), (STEPGUARD *)pgoal->pstep, 25.0f); }
