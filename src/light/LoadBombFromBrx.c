/* SPDX-License-Identifier: GPL-3.0-or-later */
#include "types.h"

struct SO;

struct BOMB;
void CSo_Clone(struct SO *pso, struct SO *psoBase);
void InferExpl(struct BOMB *bomb, struct BOMB *owner);

void LoadBombFromBrx(struct BOMB *bomb, struct BOMB *bombBase) {
    CSo_Clone((struct SO *)bomb, (struct SO *)bombBase);
    InferExpl(bomb, bomb);
}
