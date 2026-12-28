/* SPDX-License-Identifier: GPL-3.0-or-later */
#include "types.h"

struct BOMB;
void CSo_Clone(struct BOMB *bomb, struct BOMB *bombBase);
void InferExpl(struct BOMB *bomb, struct BOMB *owner);

void LoadBombFromBrx(struct BOMB *bomb, struct BOMB *bombBase) {
    CSo_Clone(bomb, bombBase);
    InferExpl(bomb, bomb);
}
