/* SPDX-License-Identifier: GPL-3.0-or-later */
#include "types.h"

struct DANCER;

void RemoveSoLoHierarchy();
void PlayDancerAnim(struct DANCER *dancer, void *animation, s32 flags);

/* Takes the dancer out of the world and stops its animation. */
void RemoveDancer(struct DANCER *dancer) {
    RemoveSoLoHierarchy();
    PlayDancerAnim(dancer, 0, 0);
}
