/* SPDX-License-Identifier: GPL-3.0-or-later */
#include "types.h"

struct BASIC;
struct CAMERAFOLLOW;
struct JOB;
struct JT;
struct PO;
struct SW;

void DropJtLoot(struct JT *pjt);
int FIsBasicDerivedFrom(struct BASIC *pbasic, int cidBase);
s32 FIsCurrentJob(struct JOB *pjob);
struct PO *PpoSwFocusBase(struct SW *psw);
void SetCurrentJob(struct JOB *pjob);
void bevy_camera_follow_activity(struct CAMERAFOLLOW *pmanager, s32 event, struct JOB *pjob);
extern struct CAMERAFOLLOW g_jobmgr;
extern struct SW g_sw;

void ActivateJobOfTask(struct JOB *pjob) {
    struct PO *ppoFocus;

    if (FIsCurrentJob(pjob) == 0) {
        bevy_camera_follow_activity(&g_jobmgr, 0x1C, pjob);
        ppoFocus = PpoSwFocusBase(&g_sw);
        if ((ppoFocus != 0) && (FIsBasicDerivedFrom((struct BASIC *)ppoFocus, 0x34) != 0)) {
            DropJtLoot((struct JT *)ppoFocus);
        }
        SetCurrentJob(pjob);
    }
}
