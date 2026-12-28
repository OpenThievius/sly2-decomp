/* SPDX-License-Identifier: GPL-3.0-or-later */
#include "act.h"

struct LO;
void InvalidateXfSegment(struct LO *plo, struct XF *pxf);
struct SO;
void SetXfKind(struct SO *pso, struct XF *pxf, int kind);

void ActivateAct(struct ACT *pact) {
    SetXfKind((struct SO *)pact->palo, pact->pxf, pact->xfk);
    InvalidateXfSegment((struct LO *)pact->palo, pact->pxf);
}
