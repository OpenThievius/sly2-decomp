// SPDX-License-Identifier: GPL-3.0-or-later
#include "jobmenu.h"
#include "stackframe.h"
#include "taskorder.h"
extern "C" {
int func_00163430(JOB *);
void StopBlotSpriteLabel(BLOT *, int);
void *memmove(void *, const void *, unsigned int);
void *memset(void *, int, u64);
void qsort(void *, int, u64, int (*)(const void *, const void *));
int func_00165C28(const void *, const void *);
}
extern "C" void JobMenu_BuildList(JOBMENU *menu)
{
    TASKFRAME tasks;
    for (int index = 0; index < menu->cent; index++) {
        JOBROW *item = &menu->aent[index];
        if (item->label != -1) {
            StopBlotSpriteLabel(menu->pblot, item->label);
            item->label = -1;
        }
        if (item->labelDone != -1) {
            StopBlotSpriteLabel(menu->pblot, item->labelDone);
            item->labelDone = -1;
        }
    }
    menu->isel = 0;
    menu->cent = 0;
    memset(menu->aent, 0, 0);
    CStackFrame_Construct(&tasks);
    OrderTasks(&tasks.count, &tasks.tasks);
    qsort(tasks.tasks, tasks.count, sizeof(TASK *), func_00165C28);
    switch (menu->page) {
    case JOBPAGE_Jobs: {
        JOB *previous = 0;
        for (int index = 0; index < tasks.count; index++) {
            JOB *owner = tasks.tasks[index]->job;
            if (owner != 0 && previous != owner) {
                previous = owner;
                if (func_00163430(owner) > 0 && owner->field_0x6C != -1) {
                    JOBROW *item = &menu->aent[menu->cent];
                    menu->cent++;
                    item->pjob = owner;
                    item->labelDone = -1;
                    item->label = -1;
                    if (menu->pjobSel == owner)
                        menu->isel = (int)(item - menu->aent);
                }
            }
        }
        break;
    }
    case JOBPAGE_Tasks: {
        int seen = 0;
        for (int index = 0; index < tasks.count; index++) {
            TASK *task = tasks.tasks[index];
            if (menu->pjobSel == task->job && task->labelId != -1) {
                if (seen != 0 && task->state == 0)
                    break;
                JOBROW *item = &menu->aent[menu->cent++];
                item->labelDone = -1;
                item->label = -1;
                item->ptask = task;
                int state = task->state;
                if (state == 1)
                    seen = 1;
                if (state == 0)
                    break;
            }
        }
        break;
    }
    }
    int count = menu->cent;
    int keep = menu->crowMax;
    if (count > keep) {
        memmove(menu->aent, &menu->aent[count - keep], keep * sizeof(JOBROW));
        int dropped = menu->cent - menu->crowMax;
        if (dropped < menu->isel)
            menu->isel -= dropped;
        else
            menu->isel = 0;
        menu->cent = menu->crowMax;
    }
    JobMenu_Select(menu, menu->isel);
    CStackFrame_Destructor(&tasks, 2);
}
