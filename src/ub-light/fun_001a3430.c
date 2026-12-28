/* SPDX-License-Identifier: GPL-3.0-or-later */
#include "light.h"

void AddLoHierarchy(struct LO *plo);
void RebuildLight(struct LIGHT *light);

void func_001A3430(struct LIGHT *light) {
    AddLoHierarchy(light);
    RebuildLight(light);
}
