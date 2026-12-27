// SPDX-License-Identifier: GPL-3.0-or-later
#include "step.h"
#include "geom.h"
#include "vu0inline.h"
#include "jt.h"

extern "C" {
extern QW g_2a2dc0; /* up */
extern QW g_2a2dd0; /* zero */
void RemoveSoGeomsFromOxa(SO *);
void AddSoGeomsToOxa(SO *);
struct BASIC;
int FIsBasicDerivedFrom(BASIC *pbasic, int cidBase);
void CloneCloth(GEOM *, XF *, int, GEOM *);
void EnsureSogeomLvo(GEOM *);
void TransformGeom(const MATRIX4 *, GEOMSHAPE *, GEOMSHAPE *);
}

/* Clones the hull shape into the step's next GEOM, with two or three vertices added: posLocal, the point field_0x214 above it, and the
   zero vector when the source's cfixed equals its vertex count and the step is not of class 0x34 */
extern "C" void CloneStepHullGeom(STEP *pstep, GEOM *pgeomSource)
{
    if ((int)(pstep->grfo >> 60) & 1)
        RemoveSoGeomsFromOxa(pstep);
    int fOrigin = 0;
    pstep->pgeomHull = &pstep->ageom[pstep->cgeom++];
    if (!FIsBasicDerivedFrom(pstep, CID_JT))
        fOrigin = pgeomSource->cfixed == pgeomSource->shapeLocal.cpos;
    CloneCloth(pgeomSource, pstep->pxfRoot, !fOrigin ? 2 : 3, pstep->pgeomHull);
    EnsureSogeomLvo(pstep->pgeomHull);

    float zLowest = 3.4028235e38f;
    for (int ipos = 0; ipos < pstep->pgeomHull->cfixed; ipos++) {
        float z = ((VECTOR *)pstep->pgeomHull->shapeLocal.apos)[ipos].z;
        zLowest = zLowest < z ? zLowest : z;
    }
    pstep->zHullLowest = zLowest;

    int ipos = pstep->pgeomHull->cfixed;
    pstep->pgeomHull->cfixed = ipos + 2;
    pstep->pgeomHull->shapeLocal.apos[ipos] = pstep->posLocal;
    VectorHolder height = VectorHolderFromMemory(pstep->field_0x214);
    pstep->pgeomHull->shapeLocal.apos[ipos + 1] = ScaleAddX(pstep->posLocal, g_2a2dc0, height.m_q);
    if (fOrigin)
        pstep->pgeomHull->shapeLocal.apos[ipos + 2] = g_2a2dd0;

    TransformGeom(&pstep->pgeomHull->pxf->matWorld, &pstep->pgeomHull->shapeLocal, &pstep->pgeomHull->shapeWorld);
    pstep->ppos = &pstep->pgeomHull->shapeWorld.apos[ipos];
    pstep->pposBumper = &pstep->pgeomHull->shapeWorld.apos[ipos + 1];
    if ((int)(pstep->grfo >> 60) & 1)
        AddSoGeomsToOxa(pstep);
}
