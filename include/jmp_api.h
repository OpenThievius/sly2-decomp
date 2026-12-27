/* SPDX-License-Identifier: GPL-3.0-or-later */
/* Declarations of functions that several sources call. */
#ifndef SLY2_JMP_API_H
#define SLY2_JMP_API_H
#include "types.h"

struct JMP;

extern "C" {
QW GetJmpLaunchVelocity(JMP *pjmp, int state);
}

#endif
