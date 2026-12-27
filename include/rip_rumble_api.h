/* SPDX-License-Identifier: GPL-3.0-or-later */
/* Declarations of functions that several sources call. */
#ifndef SLY2_RIP_RUMBLE_API_H
#define SLY2_RIP_RUMBLE_API_H
#include "types.h"

struct VEHICLE;

extern "C" {
void SetVehicleAiState(struct VEHICLE *vehicle, s32 aiState);
}

#endif
