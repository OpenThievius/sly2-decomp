#include "job.h"
#include "tasktoggle.h"
#include "new_161458_api.h"
extern "C" {
void AddJobToggle(JOB *job, int oid, int state, int oidParent, int levelRow) {
    if (job->disabled == 0) {
        int index = job->ctoggle;
        if (index < JOB_ENTRY_MAX) {
            TASKTOGGLE *toggle = &job->atoggle[index];
            job->ctoggle = index + 1;
            toggle->oid = oid;
            toggle->oidParent = oidParent;
            toggle->grfState = GrfOfState(state);
            toggle->levelRow = levelRow;
        }
    }
}
}
