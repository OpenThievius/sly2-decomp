// SPDX-License-Identifier: GPL-3.0-or-later
#include "jsg.h"

extern "C" {
void StopSeqnode(void *);
void func_001E0120(struct JSG *jsg);
void SetAloFreezeMode(LO *plo, int freezeMode);
}

extern "C" void StopJsg(JSG *pjsg)
{
    if (pjsg->fRunning == 0)
        return;
    pjsg->psoSubject = 0;
    pjsg->tRun = 0.0f;
    pjsg->fRunning = 0;
    DLI dli;
    PushDli(&dli, &pjsg->dlSeqnode);
    void *pseqnode;
    for (pseqnode = PvStep(&dli); pseqnode != 0; pseqnode = PvStep(&dli))
        StopSeqnode(pseqnode);
    func_001E0120(pjsg);
    if (pjsg->fLatched != 0) {
        SetAloFreezeMode(pjsg, 2);
        unsigned grf = pjsg->grfSw;
        if (((grf ^ 1) & 1) != 0)
            pjsg->pgrfentry->grf = (int)pjsg->pgrfentry->grf & ~2;
        else
            pjsg->grfSw = (int)grf & ~2;
    }
    pjsg->HandleSpliceEvent(6, 0, 0, 0, 0);
    PopDli(&dli);
}
