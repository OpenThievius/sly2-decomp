// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
#include "cref.h"
#include "jobmgr.h"
extern "C" {
extern "C" CRef SetSaveValueByName(const CRef &value, const char *first, ...);
int sprintf(char *, const char *, ...);
extern "C" void bevy_camera_follow_activity(JOBMGR *mgr, int event, void *arg);
extern const char RO_002A79A0[];
extern const char RO_002A79A8[];
extern const char RO_002A79B8[];
extern JOBMGR g_jobmgr;
}

extern "C" void SetGadgetAcquired(int gadget, int acquired)
{
    CRef ref;
    char name[0x20];
    ref.m_tagk = TAGK_Nil;
    sprintf(name, RO_002A79A0, gadget);
    ref = SetSaveValueByName(CRef(acquired != 0, TAGK_Bool), RO_002A79A8, RO_002A79B8, name, 0);
    if (acquired != 0) {
        g_jobmgr.gadget = gadget;
        bevy_camera_follow_activity(&g_jobmgr, 0x3B, 0);
    }
}
