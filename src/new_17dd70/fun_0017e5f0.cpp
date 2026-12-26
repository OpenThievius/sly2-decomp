#include "sly2.h"
#include "stepguard.h"
extern "C" int func_001C1FA0(void *, STEPGUARD *, float);
#include "goals.h"
int func_0017E5F0(GOALFOLLOWROUTE *pgoal){ return func_001C1FA0((char *)pgoal->proute + 0x60 + (pgoal->index << 5), (STEPGUARD *)pgoal->pstep, 25.0f); }
