/* SPDX-License-Identifier: GPL-3.0-or-later */
#include "cplcy.h"

void SetK30CamMinDistance(struct K30CAM *camera, f32 minDistance) {
    camera->minDistance = minDistance;
}
