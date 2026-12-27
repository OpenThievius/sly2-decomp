/* SPDX-License-Identifier: GPL-3.0-or-later */
/* Declarations of functions that several sources call. */
#ifndef SLY2_BOMB_API_H
#define SLY2_BOMB_API_H
#include "types.h"

struct BOMB;
struct SO;

extern "C" {
void PrepareBombDetonation(BOMB *self, QW pos, QW up);
void GetBombVictims(BOMB *pbomb, int *pcpso, SO ***papso);
}

#endif
