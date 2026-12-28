/* SPDX-License-Identifier: GPL-3.0-or-later */
#include "light.h"

void AddLoHierarchy(struct LO *plo);
void RebuildLight(struct LIGHT *light);

void ActivateLight(struct LIGHT *light) {
    AddLoHierarchy(light);
    RebuildLight(light);
}
