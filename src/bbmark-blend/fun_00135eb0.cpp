// SPDX-License-Identifier: GPL-3.0-or-later
#include "bentley.h"
#include "geom.h"
#include "xp.h"
struct JTPIPE;
struct ATTACH;
extern "C" void AddSafePointOnGeom(void *plist, GEOM *pgeom, QW pos);
extern "C" void AddAttachSafePoint(ATTACH *pattach);
extern "C" void UpdateJtPipeLook(JTPIPE *pjtpipe);

extern "C" void func_00135EB0(BENTLEY *pbentley)
{
    switch (pbentley->state) {
    case 0: case 1: case 5: case 6: case 7: case 11: case 12: case 14: {
        XP *pcontact = (XP *)pbentley->psoSurface;
        if (pcontact) {
            float zNormal = pcontact->vecNormal.z;
            if (zNormal > 0.7f) {
                if (!(pcontact->axpd[1].pso->grfso & 0x20000000UL)) {
                    if (pbentley->field_0x108C == 0)
                        AddSafePointOnGeom(pbentley->PvPart9E0(), pcontact->axpd[1].pgeom, pcontact->axpd[1].posConv);
                }
            }
        }
        break;
    }
    case 3:
        AddAttachSafePoint((ATTACH *)pbentley->PvAttach());
        break;
    case 13:
        UpdateJtPipeLook((JTPIPE *)pbentley->PvPipe());
        break;
    }
}
