// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
#include "lo.h"
#include "rsmg.h"
#include "so.h"
#include "sma.h"
extern "C" int CploFindSwObjects_thunk(void *, int, int, int, int, void **);
extern "C" int FIsBasicDerivedFrom(BASIC *pbasic, int cidBase);
extern "C" SMA *PsmaFindAlo(void *paloRoot, int oid);
extern "C" void SubscribeLoObject(BASIC *plo, BASIC *ploTarget);
extern "C" void SnapSmaToGoal(SMA *psma, int oid);
extern "C" void SetSmaGoal__FP3SMA3OID(SMA *psma, int oid);
extern "C" void TriggerRsmgEntry(void *psw, RSMG *prsmg, int ploContext, int flags, void *subscriber, void **ppsma)
{
    void *aploRoot[4];
    if (ppsma)
        *ppsma = 0;
    if (CploFindSwObjects_thunk(psw, 0x204, prsmg->oidRoot, ploContext, 1, aploRoot) != 1)
        return;
    if (!FIsBasicDerivedFrom((BASIC *)aploRoot[0], CID_SO))
        return;
    SMA *psma = PsmaFindAlo(aploRoot[0], prsmg->oidSM);
    if (!psma)
        return;
    int oidGoal = (flags & 1) ? prsmg->oidTriggerGoal : prsmg->oidUntriggerGoal;
    if (oidGoal == -1)
        return;
    if (subscriber) {
        *ppsma = psma;
        psma->OnAdd();
        SubscribeLoObject(psma, (BASIC *)subscriber);
    }
    if (flags & 2)
        SnapSmaToGoal(psma, oidGoal);
    else
        SetSmaGoal__FP3SMA3OID(psma, oidGoal);
}
