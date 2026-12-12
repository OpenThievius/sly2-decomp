#include "sly2.h"
#include "job.h"
extern "C" void UpdateLo(JOB *);
extern "C" int FBlotLabelPlaying(void *, int);
extern "C" void PublishJobEnd(JOB *);
extern "C" void SetJobEndSequence(JOB *, int);
extern "C" void AdvanceAfterJobEnd(JOB *);
extern "C" void UpdateJob(JOB *pjob)
{
    UpdateLo(pjob);
    switch (pjob->field_0xC4) {
    case 1:
        if (FBlotLabelPlaying(pjob->field_0xB8, pjob->field_0xB0) == 0) {
            PublishJobEnd(pjob);
            if (pjob->field_0xC0 != 0 || pjob->field_0xCC != 0)
                SetJobEndSequence(pjob, 3);
            else
                SetJobEndSequence(pjob, 2);
        }
        break;
    case 2:
        if (FBlotLabelPlaying(pjob->field_0xB8, pjob->field_0xB4) == 0) {
            AdvanceAfterJobEnd(pjob);
            SetJobEndSequence(pjob, 0);
        }
        break;
    case 3:
        if (FBlotLabelPlaying(pjob->field_0xBC, 0x30f) == 0)
            AdvanceAfterJobEnd(pjob);
        break;
    }
}
