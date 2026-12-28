/* SPDX-License-Identifier: GPL-3.0-or-later */
#include "light.h"
struct LIGHT;
struct LO;

struct SW;
extern struct SW g_sw;

void AddLoGrfEntry(struct LO *plo);
void AddLightToSw(struct SW *sw, struct LIGHT *light);

void OnLightAdd(struct LIGHT *light) {
    AddLoGrfEntry(light);
    AddLightToSw(&g_sw, light);
}
