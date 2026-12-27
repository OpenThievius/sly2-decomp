/* SPDX-License-Identifier: GPL-3.0-or-later */
/* Declarations of functions that several sources call. */
#ifndef SLY2_SW_API_H
#define SLY2_SW_API_H
#include "types.h"

struct SL;
struct SW;

extern "C" {
SL *PdlFromSwCid(SW *psw, s32 cid);
}

#endif
