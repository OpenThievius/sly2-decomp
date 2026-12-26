// SPDX-License-Identifier: GPL-3.0-or-later
#include "murray.h"
#include "so.h"
#include "geom.h"
#include "xp.h"
extern "C" void AddSafePointOnGeom(void *, GEOM *, QW);
extern "C" void func_001942F0(void *);
extern "C" void UpdateJtPipeLook(void *);

extern "C" void UpdateMurrayStandOn(MURRAY *self)
{
    switch (self->state) {
    case 0: case 1: case 4: case 5: case 7: case 8: case 9: case 10: case 18: case 21: {
        XP *pcontact = (XP *)self->psoSurface;
        if (pcontact) {
            float level = pcontact->vecNormal.z;
            if (0.7f < level) {
                if (!(pcontact->axpd[1].pso->grfso & 0x20000000UL)) {
                    if (self->field_0x108C == 0)
                        AddSafePointOnGeom(self->PvPart9E0(), pcontact->axpd[1].pgeom, pcontact->axpd[1].posConv);
                }
            }
        }
        break;
    }
    case 13:
        func_001942F0(self->PvAttach());
        break;
    case 20:
        UpdateJtPipeLook(self->PvPipe());
        break;
    }
}
