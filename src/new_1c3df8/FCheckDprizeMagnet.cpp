// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
#include "dprize.h"
#include "po.h"
#include "geom.h"
#include "xf.h"
#include "vu0inline.h"
#include "sbi.h"
extern "C" {
struct LO;
s128 PosLoWorld(LO *plo);
struct BSP;
int CsbiIntersectSphereBsp__FP6VECTORfiP3BSPT3P4GEOMiP3SBI(QW posCenter, float radius, GEOM *pgeom, int cbspMax, int cbspPruned, BSP *abspPruned, int csbiMax, SBI *asbi);
extern float g_sMagnetDprizeMax;
}

// Collects the prize when it is near the magnet's object: at once inside the magnet's radius, else when the prize's sphere
// meets one of the object's shapes. Shapes with flag bit 50 are skipped. Nothing beyond g_sMagnetDprizeMax is tested. Returns 1 when the
// prize was collected.
extern "C" int FCheckDprizeMagnet(DPRIZE *pdprize, MAGNET *pmagnet)
{
    SBI sbi;
    if (pmagnet->field_0x0 == 0)
        return 0;
    if (pmagnet->ppo == 0)
        return 0;
    float sSq = LaneXMoved(SquaredLength(VectorSub(PosLoWorld(pdprize), PosLoWorld(pmagnet->ppo))));
    if (g_sMagnetDprizeMax * g_sMagnetDprizeMax < sSq)
        return 0;
    if (sSq < pmagnet->radius * pmagnet->radius) {
        pdprize->SetDprizes(DPRIZES_COLLECTED);
        return 1;
    }
    for (int igeom = 0; igeom < pmagnet->ppo->cgeom; igeom++) {
        GEOM *pgeom = &pmagnet->ppo->ageom[igeom];
        if (pgeom->grf & GEOM_HIDDEN)
            continue;
        if (pgeom->grf & GEOM_SPHERE) {
            float reach = pdprize->field_0x1DC + pgeom->radius;
            float sSqShape = LaneXMoved(SquaredLength(VectorSub(PosLoWorld(pdprize), pgeom->pxf->matWorld.row[3])));
            if (sSqShape < reach * reach) {
                pdprize->SetDprizes(DPRIZES_COLLECTED);
                return 1;
            }
            continue;
        }
        if (CsbiIntersectSphereBsp__FP6VECTORfiP3BSPT3P4GEOMiP3SBI(PosLoWorld(pdprize), pdprize->field_0x1DC, pgeom, 0x7FFFFFFF, 0, 0, 1, &sbi) != 0) {
            pdprize->SetDprizes(DPRIZES_COLLECTED);
            return 1;
        }
    }
    return 0;
}
