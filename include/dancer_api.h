/* SPDX-License-Identifier: GPL-3.0-or-later */
/* Declarations of functions that several sources call. */
#ifndef SLY2_DANCER_API_H
#define SLY2_DANCER_API_H
#include "types.h"

struct DANCER;
struct LO;

extern "C" {
LO *PaloFindDancerAnim(DANCER *dancer, s32 oid);
}

#endif
