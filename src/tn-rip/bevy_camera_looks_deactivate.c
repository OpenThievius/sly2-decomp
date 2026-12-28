/* SPDX-License-Identifier: GPL-3.0-or-later */
#include "cplcy.h"

void DeactivateCplcy(struct CPCLOSE *, s32, s32);
void SetResetFlag__FP2CM(struct CM *);
void ReleaseAct(s32 *);
extern struct CM g_cm;

void bevy_camera_looks_deactivate(struct CPCLOSE *close, s32 arg1, s32 arg2) {
    ReleaseAct(&close->lookat);
    SetResetFlag__FP2CM(&g_cm);
    DeactivateCplcy(close, arg1, arg2);
}
