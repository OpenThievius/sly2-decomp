// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
#include "sw.h"
#include "job.h"
#include "blot.h"

struct HudView {
    u32 field_0x0, field_0x4;
    BLOT *pblot;
};
struct TaskFrame {
    int frame, count;
    TASK **tasks;
};
extern "C" SW B_003DD490;
extern "C" void CStackFrame_Construct(void *);
extern "C" void CStackFrame_Destructor(void *, int);
extern "C" void OrderTasks(int *, TASK ***);
extern "C" int FTaskComplete(TASK *);
extern "C" void qsort(void *, unsigned, unsigned, int (*)(const void *, const void *));
extern "C" int func_00165C28(TASK **, TASK **);

extern "C" void func_0019D948(HudView *hud)
{
    BLOT *blot = hud->pblot;
    if (blot) {
        blot->alabel[0] = blot->alabel[1] = -1;
        SW *sw = &B_003DD490;
        JOB *job = sw->pjobCurrent;
        if (job) {
            int id = job->field_0x6C;
            if (id != -1) {
                hud->pblot->alabel[0] = id;
                int label = 1;
                TaskFrame frame;
                CStackFrame_Construct(&frame);
                OrderTasks(&frame.count, &frame.tasks);
                qsort(frame.tasks, frame.count, sizeof(TASK *), (int (*)(const void *, const void *))func_00165C28);
                for (int i = 0; i < frame.count; ++i) {
                    TASK *task = frame.tasks[i];
                    if (sw->pjobCurrent == task->job && task->labelId != -1 && !FTaskComplete(task)) {
                        hud->pblot->alabel[label] = task->labelId;
                        break;
                    }
                }
                CStackFrame_Destructor(&frame, 2);
            }
        }
    }
}
