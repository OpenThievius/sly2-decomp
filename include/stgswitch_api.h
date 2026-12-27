/* SPDX-License-Identifier: GPL-3.0-or-later */
/* Declarations of functions that several sources call. */
#ifndef SLY2_STGSWITCH_API_H
#define SLY2_STGSWITCH_API_H
#include "types.h"

struct STGSWITCH;

extern "C" {
s32 FStgSwitchDone(STGSWITCH *pstg);
}

#endif
