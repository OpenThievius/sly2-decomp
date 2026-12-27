#include "sly2.h"
#include "sw.h"
#include "jobmenu.h"
#include "blot.h"
#include "clock.h"
extern SW B_003DD490;
extern "C" {
void SetHandsOff(SW *psw, int grf);
void ClearHandsOff(SW *psw, int grf);
void SetBlotState(BLOT *, int);
void SetWantedBlotState(BLOT *, int);
void JobMenu_BuildList(JOBMENU *);
void JobMenu_SetPage(JOBMENU *menu, int page)
{
    if (!menu->pblot)
        page = JOBPAGE_None;
    if (page == menu->page)
        return;
    if (menu->page == JOBPAGE_None) {
        SetHandsOff(&B_003DD490, 0);
        menu->Slot10();
    }
    int pagePrev = menu->page;
    menu->page = page;
    menu->tPage = g_2dded0.tReal;
    switch (page) {
    case JOBPAGE_None:
        ClearHandsOff(&B_003DD490, 0);
        menu->Slot11();
        if (menu->pblot->blots > BLOT_STATE_RELEASED)
            SetWantedBlotState(menu->pblot, WANTED_BLOT_HIDDEN);
        menu->labelHolder2 = menu->labelHolder1 = menu->labelHolder0 = -1;
        break;
    case JOBPAGE_Jobs:
        menu->crowMax = 10;
        menu->pblot->labelVisible = 0x4E3;
        menu->pblot->labelDisappear = 0x4E2;
        if (pagePrev == JOBPAGE_Tasks)
            menu->pblot->labelAppear = 0x4E8;
        else
            menu->pblot->labelAppear = 0x4E1;
        if (menu->pblot->blots != BLOT_STATE_RELEASED) {
            SetBlotState(menu->pblot, BLOT_STATE_HIDDEN);
            SetWantedBlotState(menu->pblot, WANTED_BLOT_VISIBLE);
            menu->pblot->Update();
        }
        break;
    case JOBPAGE_Tasks:
        if (menu->isel >= 0 && menu->isel < menu->cent)
            menu->pjobSel = menu->aent[menu->isel].pjob;
        else
            menu->pjobSel = B_003DD490.pjobCurrent;
        menu->fFromJobs = pagePrev == JOBPAGE_Jobs;
        menu->crowMax = 4;
        menu->pblot->labelVisible = 0x4E6;
        menu->pblot->labelDisappear = 0x4E5;
        if (pagePrev == JOBPAGE_Jobs)
            menu->pblot->labelAppear = 0x4E7;
        else
            menu->pblot->labelAppear = 0x4E4;
        if (menu->pblot->blots != BLOT_STATE_RELEASED) {
            SetBlotState(menu->pblot, BLOT_STATE_HIDDEN);
            SetWantedBlotState(menu->pblot, WANTED_BLOT_VISIBLE);
            menu->pblot->Update();
        }
        break;
    }
    JobMenu_BuildList(menu);
    menu->Slot14(-1);
}
}
