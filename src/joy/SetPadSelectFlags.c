/* SPDX-License-Identifier: GPL-3.0-or-later */
#include "types.h"

void UpdateGrfjoytFromGrfusr__Fv(void);
extern s32 g_grfPadSelect; /* the pad-select flags */

/* Takes the controller for the given flags and updates which readers see it. */
void SetPadSelectFlags(s32 flags) {
    g_grfPadSelect |= flags;
    UpdateGrfjoytFromGrfusr__Fv();
}
