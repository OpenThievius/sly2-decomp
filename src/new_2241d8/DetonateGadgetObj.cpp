// SPDX-License-Identifier: GPL-3.0-or-later
#include "gadgetobj.h"

extern "C" {
void func_001A58D0(LO *plo, LO *ploParent, int grf);
struct LO;
s128 PosLoWorld(LO *plo);
void ExplodeGadgetBurst(GADGETOBJ *pgadget, int grftak, int damage, QW origin, float radius);

void DetonateGadgetObj(GADGETOBJ *pgadget, float radius) {
    func_001A58D0(pgadget, 0, 1);
    QW position = PosLoWorld(pgadget);
    ExplodeGadgetBurst(pgadget, pgadget->field_0x174, pgadget->field_0x178, position, radius);
}
}
