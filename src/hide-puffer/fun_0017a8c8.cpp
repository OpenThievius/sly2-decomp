// SPDX-License-Identifier: GPL-3.0-or-later
#include "stepguard.h"
#include "goals.h"
#include "clock.h"
#include "bytes8.h"
struct KT { union { struct { BYTES8 a; BYTES8 b; int c; }; int sgs[5]; }; };
extern "C" const KT RO_002A55A0;
extern "C" void Goal_Pop(void *);
extern "C" void func_001EF038(GOALB0 *);
extern "C" GOALANIM *func_00205438(STEPGUARD *, int);
void func_0017A8C8(GOALB0 *pgoal, int nState)
{
    if (pgoal->state == nState)
        return;
    Goal_Pop(&pgoal->pgoalChild);
    pgoal->state = nState;
    pgoal->tState = g_2dded0.t;
    if (nState != -1) {
        if (nState > -2) {
            if (nState < 5) {
                GOALANIM *pobj = func_00205438(((STEPGUARD *)pgoal->pstep), 0x9D);
                KT kinds = RO_002A55A0;
                pobj->sgs = kinds.sgs[pgoal->state];
                pobj->Activate();
                ((STEPGUARD *)pgoal->pstep)->fDown = (unsigned)pgoal->state < 2;
            }
        }
    } else {
        func_001EF038(pgoal);
        ((STEPGUARD *)pgoal->pstep)->fDown = 0;
    }
}
