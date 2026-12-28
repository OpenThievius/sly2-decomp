#include "job.h"
#include "sw.h"
extern "C" {
extern "C" void InitLo();
extern SW g_sw;
void InitTask(TASK *task) {
    InitLo();
    task->state = -1;
    task->pending = -1;
    task->cause = 0;
    task->labelId = -1;
    task->oidSpawn = -1;
    task->levelRow = -1;
    task->field_0xC0 = -1;
    g_sw.ctask++;
}
}
