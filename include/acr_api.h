/* SPDX-License-Identifier: GPL-3.0-or-later */
/* Declarations of functions that several sources call. */
#ifndef SLY2_ACR_API_H
#define SLY2_ACR_API_H
#include "types.h"

struct ACRAXIS;

extern "C" {
s32 IkeyFindAcrbAxis(ACRAXIS *pacr, f32 time);
}

#endif
