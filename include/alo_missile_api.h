/* SPDX-License-Identifier: GPL-3.0-or-later */
/* Declarations of functions that several sources call. */
#ifndef SLY2_ALO_MISSILE_API_H
#define SLY2_ALO_MISSILE_API_H
#include "types.h"

struct ACTVAL;

extern "C" {
void FreeAct(void *pact);
void SetActvalGoal(struct ACTVAL *pactval, QW posGoal, QW velGoal);
}

#endif
