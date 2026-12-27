// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
#include "alloc.h"
#include "geom.h"
#include "oxa.h"
#include "so.h"
#include "sbi.h"
#include "jt.h"
#include "sw.h"
#include "bomb.h"
#include "bomb_api.h"

struct VICTIMS { s32 cgeom; GEOM **ageom; s32 cpso; };
extern "C" {
extern SW B_003DD490;
s32 FFilterOxaBasic(OXA *poxaIgnore, GEOM *pgeom);
void IntersectSwBoundingSphere(float, void *, QW, void *, void *, int *, GEOM ***);
void *AllocateBackMemory(ALLOCREQ *);
struct BASIC;
int FIsBasicDerivedFrom(BASIC *pbasic, int cidBase);
struct BSP;
int CsbiIntersectSphereBsp__FP6VECTORfiP3BSPT3P4GEOMiP3SBI(QW posCenter, float radius, GEOM *pgeom, int cbspMax, int cbspPruned, BSP *abspPruned, int csbiMax, SBI *asbi);
void SortUniquePso(void *, int *, void *);
}
/* Lists, once each, the objects with a shape within the bomb's blast radius (radiusJt for a JT's), leaving out those that share the
   bomb's owner. */
extern "C" void GetBombVictims(BOMB *pbomb, int *pcpso, SO ***papso)
{
    ALLOCREQ req;
    SBI sbi;
    VICTIMS victims;
    float radius = pbomb->radius;
    float radiusJt = pbomb->radiusJt;
    float radiusQuery = radiusJt < radius ? radius : radiusJt;
    IntersectSwBoundingSphere(radiusQuery, &B_003DD490, pbomb->pos180, (void *)FFilterOxaBasic, pbomb->poxa, &victims.cgeom, &victims.ageom);
    if (victims.cgeom == 0) {
        *pcpso = 0;
        *papso = 0;
        return;
    }
    req.cb = victims.cgeom << 2;
    req.cbAlign = 0x10;
    SO **apso = (SO **)AllocateBackMemory(&req);
    victims.cpso = 0;
    for (int igeom = 0; igeom < victims.cgeom; igeom++) {
        GEOM *pgeom = victims.ageom[igeom];
        SO *pso = pgeom->pso;
        SO *powner = pso->poxa->owner;
        if (pgeom->alo == 1)
            continue;
        if (powner == pbomb->poxa->owner)
            continue;
        if (pgeom->bsp.absp != 0) {
            QW pos = pbomb->pos180;
            float radiusOwner = FIsBasicDerivedFrom(powner, CID_JT) ? pbomb->radiusJt : pbomb->radius;
            if (CsbiIntersectSphereBsp__FP6VECTORfiP3BSPT3P4GEOMiP3SBI(pos, radiusOwner, pgeom, 0x7FFFFFFF, 0, 0, 1, &sbi) == 0)
                continue;
        }
        apso[victims.cpso] = pgeom->pso;
        victims.cpso += 1;
    }
    SortUniquePso(pbomb, &victims.cpso, apso);
    *pcpso = victims.cpso;
    *papso = apso;
}
