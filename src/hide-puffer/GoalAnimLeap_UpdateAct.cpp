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
extern "C" void GoalAnimLeap_CalcAim(GOALGRAB *, LEAD *, QW *, QW *);
extern "C" QW ConvertXfPos(XF *pxfFrom, XF *pxfTo, QW pos);
extern "C" QW ConvertXfVec(XF *pxfFrom, XF *pxfTo, QW vec);
extern "C" void SetActvalGoal(struct ACTVAL *pactval, QW posGoal, QW velGoal);
extern "C" void GoalAnimLeap_UpdateAct(GOALGRAB *pgoal)
{
    LEAD lead;
    QW posAim, vecAim;
    if (pgoal->field_0x60 == 0)
        return;
    ((JT *)pgoal->psoHeld)->PredictLead(&lead, pgoal->pact->tGoal - g_2dded0.t);
    if (lead.kind == 0) {
        pgoal->field_0x60 = 0;
        return;
    }
    XF *pxf = ((SO *)pgoal->pstep)->pxfLinear;
    GoalAnimLeap_CalcAim(pgoal, &lead, &posAim, &vecAim);
    QW pos = ConvertXfPos(0, pxf->pxfParent, posAim);
    QW vec = ConvertXfVec(0, pxf->pxfParent, vecAim);
    SetActvalGoal(pgoal->pact, pos, vec);
}
