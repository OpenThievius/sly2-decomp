#include "clock.h"
#include "jsg.h"
extern "C" {
struct SEQNODE;
struct LO;
void UpdateLo(LO *plo);
void RunSeqnode(SEQNODE *pseqnode);
int FIsDlEmpty__FP2DL(DL *);
void StopJsg(JSG *);
}

extern float g_2ddf10; /* g_2dded0.dtReal */

extern "C" void UpdateJsg(JSG *pjsg, float dt)
{
    UpdateLo(pjsg);
    if (pjsg->fRunning == 0)
        return;
    unsigned grf = pjsg->grfSw;
    if (((grf ^ 1) & 1) != 0)
        grf = pjsg->pgrfentry->grf;
    pjsg->tRun = ((grf & 0x100) != 0) ? pjsg->tRun + g_2ddf10 : pjsg->tRun + g_2dded0.dt;

    DLI dli;
    PushDli(&dli, &pjsg->dlSeqnode);
    for (void *pseqnode = PvStep(&dli); pseqnode != 0; pseqnode = PvStep(&dli))
        RunSeqnode((SEQNODE *)pseqnode);
    if (FIsDlEmpty__FP2DL(&pjsg->dlSeqnode) != 0)
        StopJsg(pjsg);
    PopDli(&dli);
}
