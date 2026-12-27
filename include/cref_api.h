/* SPDX-License-Identifier: GPL-3.0-or-later */
/* Declarations of functions that several sources call. */
#ifndef SLY2_CREF_API_H
#define SLY2_CREF_API_H
#include "types.h"

struct CRef;

extern "C" {
CRef *SetScriptValueVectorByValue(CRef *self, QW vector);
}

#endif
