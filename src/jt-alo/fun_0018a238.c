// SPDX-License-Identifier: GPL-3.0-or-later
#include "slyview.h"

struct JT;

void RenderJt(struct JT *pjt);
void func_00190D10(struct SLYVIEW *self);

void func_0018A238(struct SLYVIEW *self) {
    if (self->jts == 3) {
        func_00190D10(self);
    }
    RenderJt((struct JT *)self);
}
