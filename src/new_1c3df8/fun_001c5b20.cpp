// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
#include "dprize.h"
#include "po.h"
#include "geom.h"
#include "xf.h"
#include "vu0inline.h"
struct SBI { QW pos; QW normal; int xpk; int cookie; };
extern "C" {
QW PosLoWorld(LO *);
int CsbiIntersectSphereBsp__FP6VECTORfiP3BSPT3P4GEOMiP3SBI(QW, float, GEOM *, int, int, void *, int, SBI *);
extern float D_002C0D7C;
}

// Collects the prize when it is near the magnet's object: at once inside the magnet's radius, else when the prize's sphere
// meets one of the object's shapes (bit 50 of a shape's flags skips it, bit 49 makes it a sphere, the rest are BSPs).
// Nothing beyond D_002C0D7C is tested. Returns 1 when the prize was collected.
int func_001C5B20(DPRIZE *pdprize, MAGNET *pmagnet)
{
    SBI sbi;
    if (pmagnet->field_0x0 == 0)
        return 0;
    if (pmagnet->ppo == 0)
        return 0;
    float distance = LaneXMoved(SquaredLength(VectorSub(PosLoWorld(pdprize), PosLoWorld(pmagnet->ppo))));
    if (D_002C0D7C * D_002C0D7C < distance)
        return 0;
    if (distance < pmagnet->radius * pmagnet->radius) {
        pdprize->SetDprizes(1);
        return 1;
    }
    for (int igeom = 0; igeom < pmagnet->ppo->cgeom; igeom++) {
        GEOM *pgeom = &pmagnet->ppo->ageom[igeom];
        if (pgeom->grf & (1ULL << 50))
            continue;
        if (pgeom->grf & (1ULL << 49)) {
            float reach = pdprize->field_0x1DC + pgeom->radius;
            float squared = LaneXMoved(SquaredLength(VectorSub(PosLoWorld(pdprize), pgeom->pxf->matWorld.row[3])));
            if (squared < reach * reach) {
                pdprize->SetDprizes(1);
                return 1;
            }
            continue;
        }
        if (CsbiIntersectSphereBsp__FP6VECTORfiP3BSPT3P4GEOMiP3SBI(PosLoWorld(pdprize), pdprize->field_0x1DC, pgeom, 0x7FFFFFFF, 0, 0, 1, &sbi) != 0) {
            pdprize->SetDprizes(1);
            return 1;
        }
    }
    return 0;
}
