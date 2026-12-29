#include "sly2.h"
#include "clock.h"
#include "job.h"
#ifndef __mips__
#include "sw.h"
extern SW g_sw;
#endif

struct LO;
extern "C" void UpdateLo(LO *plo);
#ifdef __mips__
extern "C" int g_sw_pjobCurrent; // g_sw.pjobCurrent
#else
#define g_sw_pjobCurrent (*(void * *)&g_sw.pjobCurrent)
#endif

extern "C" void UpdateTask(TASK *task)
{
    UpdateLo(task);
    if (task->state == 1) {
        if (task->tLimit > 0.0f) {
            float elapsed = g_2dded0.t - task->tState;
            if (elapsed < task->tLimit) {
                if (task->tLimit + g_2dded0.dt <= elapsed) {
                    SendTaskTimeLimit(task, 0);
                }
            }
        }
    }
    if (task->ploMarker != 0) {
        int showMarker = (task->state == 1);
        if (g_sw_pjobCurrent != 0) {
            showMarker = 0;
        }
        if (showMarker) {
            task->ploMarker->Add();
        } else {
            task->ploMarker->Remove();
        }
    }
}
