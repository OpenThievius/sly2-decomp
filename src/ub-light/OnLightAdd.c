/* SPDX-License-Identifier: GPL-3.0-or-later */
#include "light.h"

struct SW;
extern struct SW g_sw;

void AddLoGrfEntry(struct LIGHT *light);
void AddLightToSw(struct SW *psw, struct LIGHT *light);

void OnLightAdd(struct LIGHT *light) {
    AddLoGrfEntry(light);
    AddLightToSw(&g_sw, light);
}
