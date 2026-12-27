/* SPDX-License-Identifier: GPL-3.0-or-later */
/* Declarations of functions that several sources call. */
#ifndef SLY2_STEPRUN_STREAM_API_H
#define SLY2_STEPRUN_STREAM_API_H
#include "types.h"

struct JUMPANIM;
struct JUMPER;
struct STEP;

extern "C" {
void StartJumpAnim(struct JUMPANIM *pjumpanim, struct STEP *pso, s32 field_0x3C, struct JUMPER *pjumper);
}

#endif
