/* SPDX-License-Identifier: GPL-3.0-or-later */
#include "cplcy.h"

void SetCmFov(struct CM *, f32);
extern struct CM g_cm;

void func_0014FE28(struct CPLOOK *look) {
    look->u = 0;
    look->du = 0;
    SetCmFov(&g_cm, look->fovMin);
}
