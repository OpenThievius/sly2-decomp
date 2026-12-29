/* SPDX-License-Identifier: GPL-3.0-or-later */
/* Declarations of functions that several sources call. */
#ifndef SLY2_SO_API_H
#define SLY2_SO_API_H
#include "types.h"

struct SO;

extern "C" {
void AddSoAngularAcceleration(SO *pso, QW dw);
void SetSoImpactKind(SO *pso, s64 kind); /* sets the impact kind (0..3) */
}

#endif
