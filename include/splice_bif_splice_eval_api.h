/* SPDX-License-Identifier: GPL-3.0-or-later */
/* Declarations of functions that several sources call. */
#ifndef SLY2_SPLICE_BIF_SPLICE_EVAL_API_H
#define SLY2_SPLICE_BIF_SPLICE_EVAL_API_H
#include "cref.h"

struct CFrame;
struct CRef;

extern "C" {
CRef RefOpHitTestObjectsImpl(int builtin, int carg, CRef *aref, struct CFrame *pframe);
}

#endif
