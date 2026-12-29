/* SPDX-License-Identifier: GPL-3.0-or-later */
#include "light.h"
struct LIGHT;
struct ROWS3;
struct XFM;

void RebuildLight(struct LIGHT *light);
void RotateXfmToMat(struct XFM *pxfm, struct ROWS3 *pmat);

void RotateLightToMat(struct LIGHT *light, struct ROWS3 *pmat) {
    RotateXfmToMat(light, pmat);
    RebuildLight(light);
}
