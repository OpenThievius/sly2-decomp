// SPDX-License-Identifier: GPL-3.0-or-later
#include "ps2inline.h"
#include "vu0inline.h"
#include "gadgetobj.h"

extern "C" {
void UpdateSo(void *);
void StickGadgetObj(GADGETOBJ *, int);
QW PosLoWorld(void *);
}

extern "C" void UpdateGadgetObj(GADGETOBJ *pgadget)
{
    UpdateSo(pgadget);
    if (pgadget->state == 1 && pgadget->field_0x158 != -1)
        StickGadgetObj(pgadget, pgadget->field_0x1A0);
    if (pgadget->powner) {
        QW posGadget = PosLoWorld(pgadget);
        QW posOwner = PosLoWorld(pgadget->powner);
        int inRange = 1;
        if (pgadget->field_0x170 < LaneX(SqrtX(SquaredLength(VectorSub(posGadget, posOwner))))) {
        } else
            inRange = 0;
        if (inRange) {
            pgadget->FAbsorbWkr(0);
        }
    }
}
