/* SPDX-License-Identifier: GPL-3.0-or-later */
#include "pzo_hide.h"

/* a MOUNT seen from C (mount.h is C++ only): only the field Grab_SetState sets */
struct MOUNTVIEW {
    u8 unknown_0x0[0x294];
    void *pobjB;
};

void Mount_SetState(struct MOUNT *pmount, int newState);
void bevy_camera_follow_activity(void *mgr, int event, void *arg);
struct SOHIT;
void SoHit_SetAnimEntry(struct SOHIT *psohit, struct ANIMENTRY *pentry);
void Grab_ReleasePlayer(struct GRAB *grab);
extern char g_jobmgr;

void Grab_SetState(struct GRAB *grab, s32 state) {
    struct ANIMENTRY *pentry;

    if (grab->state != state) {
        if ((grab->state == 1) && (grab->pmount != 0)) {
            Grab_ReleasePlayer(grab);
        }
        grab->state = state;
        grab->tState = g_2dded0.t;
        switch (state) {
        case 1:
            ((struct MOUNTVIEW *)grab->pmount)->pobjB = grab->anchor;
            Mount_SetState(grab->pmount, 3);
            break;
        case 2:
            bevy_camera_follow_activity(&g_jobmgr, 0x39, grab);
            break;
        }
        if (state != -1) {
            pentry = &grab->aentry[state];
        } else {
            pentry = 0;
        }
        SoHit_SetAnimEntry(grab, pentry);
    }
}
