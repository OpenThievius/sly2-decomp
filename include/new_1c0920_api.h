/* SPDX-License-Identifier: GPL-3.0-or-later */
/* Declarations of functions that several sources call. */
#ifndef SLY2_NEW_1C0920_API_H
#define SLY2_NEW_1C0920_API_H
#include "types.h"

extern "C" {
void LeaveFrameBufferMode(int unused);
void SetFrameBufferMode(int bufmode);
}

#ifdef __cplusplus
/* Functions that several sources call. */
struct PATHZONE;

extern "C" {
s32 ClsgClipEdgeToPathzone(struct PATHZONE *pzone, QW posStart, QW posEnd, s32 mode, void *plsg, s32 clsgMax);
}
#endif

#endif
