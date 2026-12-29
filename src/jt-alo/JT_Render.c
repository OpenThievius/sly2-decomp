// SPDX-License-Identifier: GPL-3.0-or-later
#include "slyview.h"

struct JT;

void RenderJt(struct JT *pjt);
void PoseJtHangPart(struct SLYVIEW *self);

void JT_Render(struct SLYVIEW *self) {
    if (self->jts == 3) {
        PoseJtHangPart(self);
    }
    RenderJt((struct JT *)self);
}
