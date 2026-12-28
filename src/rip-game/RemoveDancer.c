/* SPDX-License-Identifier: GPL-3.0-or-later */
#include "types.h"

struct DANCER;

void RemoveSoLoHierarchy(struct SO *pso);
void PlayDancerAnim(struct DANCER *dancer, void *animation, unsigned flags);

/* Takes the dancer out of the world and stops its animation. */
void RemoveDancer(struct DANCER *dancer) {
    RemoveSoLoHierarchy(dancer);
    PlayDancerAnim(dancer, 0, 0);
}
