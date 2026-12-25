/* SPDX-License-Identifier: GPL-3.0-or-later */
#include "types.h"

void UpdateGrfjoytFromGrfusr__Fv(void);
extern s32 B_002DFBC4; /* the pad-select flags */

/* Takes the controller for the given flags and updates which readers see it. */
void SetPadSelectFlags(s32 flags) {
    B_002DFBC4 |= flags;
    UpdateGrfjoytFromGrfusr__Fv();
}
