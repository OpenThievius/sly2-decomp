/* SPDX-License-Identifier: GPL-3.0-or-later */
/* Declarations of functions that several sources call. */
#ifndef SLY2_NEW_1C90D0_API_H
#define SLY2_NEW_1C90D0_API_H
#include "types.h"

extern "C" {
s32 IsetFromCloneId(s32 cloneid);
s32 MakeCloneId(s32 iset, s32 iclone);
}

#endif
