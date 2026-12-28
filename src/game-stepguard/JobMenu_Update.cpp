#include "jobmenu.h"
#include "blot.h"
#include "joy.h"
#include "po_screen_api.h"
extern "C" {
struct MENU;
void Menu_Update(MENU *menu);
void SetBlotState(BLOT *, int);
void SetWantedBlotState(BLOT *, int);
int FJoyButtonPressed(JOY *, int);
void JobMenu_SetPage(JOBMENU *, int);
struct MENU;
void Menu_UpdateStick(MENU *pthis);
void JobMenu_UpdateBlot(JOBMENU *);
}

extern "C" void JobMenu_Update(JOBMENU *job)
{
    Menu_Update(job);
    if (job->page == JOBPAGE_None || job->pjoy == 0)
        return;
    if (job->pblot->blots == BLOT_STATE_RELEASED) {
        if (FBlotListQuiet() == 0)
            return;
        SetBlotState(job->pblot, BLOT_STATE_HIDDEN);
        SetWantedBlotState(job->pblot, WANTED_BLOT_VISIBLE);
        job->pblot->Update();
    }
    if (FJoyButtonPressed(job->pjoy, JOYBTN_Start)) {
        JobMenu_SetPage(job, JOBPAGE_None);
        return;
    }
    switch (job->page) {
    case JOBPAGE_Jobs:
        if (FJoyButtonPressed(job->pjoy, JOYBTN_Triangle)) {
            JobMenu_SetPage(job, JOBPAGE_None);
            return;
        }
        if (job->cent != 0 && FJoyButtonPressed(job->pjoy, JOYBTN_Face)) {
            JobMenu_SetPage(job, JOBPAGE_Tasks);
            return;
        }
        break;
    case JOBPAGE_Tasks:
        if (job->fFromJobs == 0 && FJoyButtonPressed(job->pjoy, JOYBTN_Triangle)) {
            JobMenu_SetPage(job, JOBPAGE_None);
            return;
        }
        if (FJoyButtonPressed(job->pjoy, JOYBTN_Face)) {
            JobMenu_SetPage(job, JOBPAGE_Jobs);
            return;
        }
        break;
    }
    Menu_UpdateStick(job);
    JobMenu_UpdateBlot(job);
}
