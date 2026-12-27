/* SPDX-License-Identifier: GPL-3.0-or-later */
/* Declarations of functions that several sources call. */
#ifndef SLY2_SLOTSO_API_H
#define SLY2_SLOTSO_API_H
#include "types.h"

struct SLOTSO;

extern "C" {
void SetSlotSoHeading(SLOTSO *slotSo, f32 radians);
}

#endif
