// SPDX-License-Identifier: GPL-3.0-or-later
#include "ps2inline.h"
#include "vu0inline.h"
#include "gadgetobj.h"

extern "C" {
struct SO;
struct LO;
void UpdateSo(SO *pso);
void StickGadgetObj(GADGETOBJ *, int);
s128 PosLoWorld(LO *plo);
}

extern "C" void UpdateGadgetObj(GADGETOBJ *pgadget)
{
    UpdateSo(pgadget);
    if (pgadget->state == 1 && pgadget->field_0x158 != -1)
        StickGadgetObj(pgadget, pgadget->field_0x1A0);
    if (pgadget->powner) {
        QW posGadget = PosLoWorld(pgadget);
        QW posOwner = PosLoWorld((LO *)pgadget->powner);
        int outOfRange = pgadget->field_0x170 < LaneX(SqrtX(SquaredLength(VectorSub(posGadget, posOwner))));
        if (outOfRange) {
            pgadget->FAbsorbWkr(0);
        }
    }
}
