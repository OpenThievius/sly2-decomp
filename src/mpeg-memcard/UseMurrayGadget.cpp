// SPDX-License-Identifier: GPL-3.0-or-later
#include "murray.h"
#include "act.h"
#include "sly2.h"
struct JOBMGR;
extern "C" {
extern ACT g_jobmgr;
extern "C" void bevy_camera_follow_activity(JOBMGR *mgr, int event, void *arg);
struct JT;
void SpendJtGadgetPower(JT *jt, int gadget);
struct ATTACH;
void StartAttach(ATTACH *pattach, unsigned kind, LO *ptarget, s32 imember);
void UseJtGadget(JT *, int);
void SetMurrayState(MURRAY *, int);
void SetMurrayChargeState(MURRAY *pmurray, int state);
}
extern "C" void UseMurrayGadget(MURRAY *pmurray, int gadget)
{
    g_jobmgr.priority = gadget;
    bevy_camera_follow_activity((JOBMGR *)&g_jobmgr, 0x3C, pmurray);
    switch (gadget) {
    case 0x14:
        SpendJtGadgetPower(pmurray, gadget);
        SetMurrayState(pmurray, 0xC);
        SetMurrayChargeState(pmurray, 0);
        SetMurrayChargeState(pmurray, 1);
        return;
    case 0xF:
        pmurray->field_0x9BC = gadget;
        pmurray->field_0x130C = pmurray->field_0x1AC4;
        StartAttach((ATTACH *)pmurray->PvAttach(), 0xB, 0, 0);
        return;
    case 0x13:
        SpendJtGadgetPower(pmurray, gadget);
        pmurray->field_0x143C = 1;
        SetMurrayState(pmurray, MURRAYS_Throw);
        return;
    case 0x16:
        SpendJtGadgetPower(pmurray, gadget);
        pmurray->field_0x13E8 = 1;
        SetMurrayState(pmurray, MURRAYS_Flop);
        return;
    case 0x15:
        pmurray->field_0x9BC = 0x15;
        StartAttach((ATTACH *)pmurray->PvAttach(), 0xB, (LO *)pmurray->field_0x10DC, 0);
        return;
    case 0x10:
        SetMurrayState(pmurray, 0x15);
        return;
    default:
        UseJtGadget(pmurray, gadget);
        return;
    }
}
