/* SPDX-License-Identifier: GPL-3.0-or-later */
#include "lookat.h"

struct LO;
void InvalidateXfSegment(struct LO *plo, struct XF *pxf);
struct SO;
void SetXfKind(struct SO *pso, struct XF *pxf, int kind);

void ActivateAct(struct LOOKAT *plookat) {
    SetXfKind((struct SO *)plookat->palo, plookat->pxf, plookat->xfkind);
    InvalidateXfSegment((struct LO *)plookat->palo, plookat->pxf);
}
