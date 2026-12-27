/* SPDX-License-Identifier: GPL-3.0-or-later */
/* Declarations of functions that several sources call. */
#ifndef SLY2_SPLICEHANDLES_API_H
#define SLY2_SPLICEHANDLES_API_H
#include "types.h"

struct CFrame;
struct VARB;
struct VARBHANDLE;

extern "C" {
VARBHANDLE *func_0012B0E8(VARBHANDLE *result, VARB *src, CFrame *frame, u64 arg);
}

#endif
