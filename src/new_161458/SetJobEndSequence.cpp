#include "sw.h"
#include "types.h"
#include "blot.h"
#include "grfentry.h"
#include "job.h"
#include "clock.h"
extern "C" {
void ClearHandsOff(SW *psw, int grf);
int FTaskComplete(TASK *);
extern "C" void SetHandsOff(SW *psw, int grf);
void SetAloFreezeMode(LO *plo, int freezeMode);
void PlayBlotSpriteLabel(BLOT *, int);
extern SW g_sw;
void SetJobEndSequence(JOB *pjob, int stateEnd) {
    if (pjob->stateEnd == stateEnd) return;
    if (pjob->stateEnd == JOBEND_None) {
        pjob->ptaskFollow = 0;
        for (int index = 0; index < pjob->ptaskEnd->cdep; index++) {
            TASK *ptask = pjob->ptaskEnd->adep[index];
            if (ptask->plo != 0) {
                pjob->ptaskFollow = ptask;
                break;
            }
        }
        if (pjob->ptaskFollow != 0) {
            for (int dep = 0; dep < pjob->ptaskFollow->cprereq; dep++) {
                TASK *ptaskPrereq = pjob->ptaskFollow->aprereq[dep];
                if (ptaskPrereq == pjob->ptaskEnd) continue;
                if (FTaskComplete(ptaskPrereq) == 0) {
                    pjob->ptaskFollow = 0;
                    break;
                }
            }
        }
        SetAloFreezeMode(pjob, 1);
        if (!(pjob->grfSw & 1))
            pjob->pgrfentry->grf |= 0x102;
        else
            pjob->grfSw |= 0x102;
        SetHandsOff(&g_sw, 2);
    }
    pjob->stateEnd = stateEnd;
    pjob->tEndState = g_2dded0.t;
    switch (stateEnd) {
    case JOBEND_None:
        if (pjob->pblotEnd != 0) {
            pjob->pblotEnd->Hide();
        }
        if (pjob->pblotComplete != 0) {
            pjob->pblotComplete->Hide();
        }
        SetAloFreezeMode(pjob, 2);
        {
            sptr grf = pjob->grfSw;
            if (!(grf & 1))
                pjob->pgrfentry->grf = (s32)pjob->pgrfentry->grf & ~0x102;
            else
                pjob->grfSw = grf & ~0x102;
        }
        ClearHandsOff(&g_sw, 2);
        return;
    case JOBEND_Complete:
        pjob->pblotComplete->Select(-1);
        PlayBlotSpriteLabel(pjob->pblotComplete, pjob->labelComplete);
        return;
    case JOBEND_EndBlot:
        pjob->pblotEnd->Select(-1);
        return;
    case JOBEND_Close:
        PlayBlotSpriteLabel(pjob->pblotComplete, pjob->labelClose);
        break;
    }
}
}
