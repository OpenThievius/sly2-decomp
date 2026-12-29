/* SPDX-License-Identifier: GPL-3.0-or-later */
/* Declarations of functions that several sources call. */
#ifndef SLY2_SOHIT_API_H
#define SLY2_SOHIT_API_H
#include "types.h"

struct SOHIT;

extern "C" {
s32 SoHit_FAnimDone(SOHIT *psohit);
}

#endif
