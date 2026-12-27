// SPDX-License-Identifier: GPL-3.0-or-later
#include "geom.h"
#include "so.h"
#include "po.h"
#include "oxa.h"

extern "C" {
struct BASIC;
int FIsBasicDerivedFrom(BASIC *pbasic, int cidBase);

/* A shape filter: rejects shapes with flag bit 48 and shapes whose owner derives from PO or from class 0x4F */
int FFilterDprizeObjects(void *psensor, GEOM *pgeom) {
    if (pgeom->grf & (1UL << 48)) {
        return 0;
    }
    SO *psoOwner = pgeom->pso->poxa->owner;
    int fTaken;
    if (FIsBasicDerivedFrom(psoOwner, CID_PO)) {
        fTaken = 0;
    } else {
        if (FIsBasicDerivedFrom(psoOwner, 0x4F))
            return 0;
        fTaken = 1;
    }
    return fTaken;
}
}
