#include "sly2.h"
#include "job.h"
struct LO;
extern "C" void UpdateLo(LO *plo);
struct BLOT;
extern "C" int FBlotLabelPlaying(BLOT *pblot, int label);
extern "C" void SetJobEndSequence(JOB *, int);
extern "C" void UpdateJob(JOB *pjob)
{
    UpdateLo(pjob);
    switch (pjob->stateEnd) {
    case JOBEND_Complete:
        if (FBlotLabelPlaying(pjob->pblotComplete, pjob->labelComplete) == 0) {
            PublishJobEnd(pjob);
            if (pjob->ptaskFollow != 0 || pjob->ploWarpEnd != 0)
                SetJobEndSequence(pjob, JOBEND_EndBlot);
            else
                SetJobEndSequence(pjob, JOBEND_Close);
        }
        break;
    case JOBEND_Close:
        if (FBlotLabelPlaying(pjob->pblotComplete, pjob->labelClose) == 0) {
            AdvanceAfterJobEnd(pjob);
            SetJobEndSequence(pjob, JOBEND_None);
        }
        break;
    case JOBEND_EndBlot:
        if (FBlotLabelPlaying(pjob->pblotEnd, 0x30F) == 0)
            AdvanceAfterJobEnd(pjob);
        break;
    }
}
