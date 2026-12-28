/* SPDX-License-Identifier: GPL-3.0-or-later */
#include "light.h"

struct LIGHT;
struct LO;
struct LO;
void PostLoLoad(struct LO *plo);
void RebuildLight(struct LIGHT *light);

void PostLightLoad(struct LIGHT *light) {
    PostLoLoad((struct LO *)light);
    RebuildLight(light);
}
