// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
#include "clock.h"
#include "jt.h"
#include "xf.h"
#include "so.h"
#include "act.h"
#include "stepguard.h"
#include "goals.h"
#include "lead.h"
extern "C" void func_0017AA78(GOALGRAB *, LEAD *, QW *, QW *);
extern "C" QW ConvertXfPos(int, XF *, QW);
extern "C" QW ConvertXfVec(int, XF *, QW);
extern "C" void SetActvalGoal(ACTVAL *, QW, QW);
void func_0017ABC8(GOALGRAB *pgoal)
{
    LEAD query;
    QW posAim, vecAim;
    if (pgoal->field_0x60 == 0)
        return;
    ((JT *)pgoal->psoHeld)->PredictLead(&query, pgoal->pact->tGoal - g_2dded0.t);
    if (query.kind == 0) {
        pgoal->field_0x60 = 0;
        return;
    }
    XF *xf = ((SO *)pgoal->pstep)->pxfLinear;
    func_0017AA78(pgoal, &query, &posAim, &vecAim);
    QW pos = ConvertXfPos(0, xf->pxfParent, posAim);
    QW vec = ConvertXfVec(0, xf->pxfParent, vecAim);
    SetActvalGoal(pgoal->pact, pos, vec);
}
