#include "jobmenu.h"
#include "blot.h"
extern "C" {
void SwitchBlotSpriteLabel(BLOT *blot, s32 label, s32 *currentLabel);
struct JOB;
s32 FEndTaskComplete(struct JOB *pjob);
int FTaskComplete(TASK *);
}

extern "C" void JobMenu_UpdateBlot(JOBMENU *pjobmenu)
{
    if (pjobmenu->pblot->blots != BLOT_STATE_VISIBLE)
        return;
    for (int irow = 0; irow < pjobmenu->cent; irow++) {
        JOBROW *prow = &pjobmenu->aent[irow];
        int labelRow = (irow == pjobmenu->isel) ? 0x4FD + irow : 0x4E9 + irow;
        SwitchBlotSpriteLabel(pjobmenu->pblot, labelRow, &prow->label);
        int fComplete = 0;
        switch (pjobmenu->page) {
        case JOBPAGE_Jobs:
            fComplete = FEndTaskComplete(prow->pjob);
            break;
        case JOBPAGE_Tasks:
            fComplete = FTaskComplete(prow->ptask);
            break;
        }
        SwitchBlotSpriteLabel(pjobmenu->pblot, fComplete != 0 ? 0x507 + irow : -1, &prow->labelDone);
    }
}
