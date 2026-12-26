#include "job.h"
#include "tasktoggle.h"
extern "C" {
int GrfOfState(int);
void AddJobToggle(JOB *job, int oid, int state, int oidParent, int levelRow) {
    if (job->disabled == 0) {
        int index = job->ctoggle;
        if (index < 0x20) {
            TASKTOGGLE *toggle = (TASKTOGGLE *)job->atoggle + index;
            job->ctoggle = index + 1;
            toggle->oid = oid;
            toggle->oidParent = oidParent;
            toggle->grfState = GrfOfState(state);
            toggle->levelRow = levelRow;
        }
    }
}
}
