// SPDX-License-Identifier: GPL-3.0-or-later
#include "step.h"
#include "geom.h"
#include "vu0inline.h"

/* a vertex block of a GEOM (0x78 in the shape's own space, 0x90 in world space) */
struct GEOMPOINTS { s32 cpos; QW *apos; };

extern "C" {
extern QW g_2a2dc0; /* up */
extern QW g_2a2dd0; /* zero */
void RemoveSoGeomsFromOxa(SO *);
void AddSoGeomsToOxa(SO *);
int FIsBasicDerivedFrom(void *, int);
void CloneCloth(GEOM *, XF *, int, GEOM *);
void EnsureSogeomLvo(GEOM *);
void TransformGeom(const MATRIX4 *, GEOMPOINTS *, GEOMPOINTS *);
}

/* Clones the hull shape into the step's next GEOM, with two or three vertices added: posLocal, the point field_0x214 above it, and the
   zero vector when the source's cfixed equals its vertex count and the step is not of class 0x34 */
extern "C" void CloneStepHullGeom(STEP *pstep, GEOM *pgeomSource)
{
    if ((int)(pstep->grfo >> 60) & 1)
        RemoveSoGeomsFromOxa(pstep);
    int fOrigin = 0;
    pstep->pgeomHull = &pstep->ageom[pstep->cgeom++];
    if (!FIsBasicDerivedFrom(pstep, 0x34))
        fOrigin = pgeomSource->cfixed == ((GEOMPOINTS *)pgeomSource->field_0x78)->cpos;
    CloneCloth(pgeomSource, pstep->pxfRoot, !fOrigin ? 2 : 3, pstep->pgeomHull);
    EnsureSogeomLvo(pstep->pgeomHull);

    float zLowest = 3.4028235e38f;
    for (int ipos = 0; ipos < pstep->pgeomHull->cfixed; ipos++) {
        float z = ((VECTOR *)((GEOMPOINTS *)pstep->pgeomHull->field_0x78)->apos)[ipos].z;
        zLowest = zLowest < z ? zLowest : z;
    }
    pstep->zHullLowest = zLowest;

    int ipos = pstep->pgeomHull->cfixed;
    pstep->pgeomHull->cfixed = ipos + 2;
    ((GEOMPOINTS *)pstep->pgeomHull->field_0x78)->apos[ipos] = pstep->posLocal;
    VectorHolder height = VectorHolderFromMemory(pstep->field_0x214); // retail: lw rX,off(rY); qmtc2.ni rX
    ((GEOMPOINTS *)pstep->pgeomHull->field_0x78)->apos[ipos + 1] = ScaleAddX(pstep->posLocal, g_2a2dc0, height.m_q);
    if (fOrigin)
        ((GEOMPOINTS *)pstep->pgeomHull->field_0x78)->apos[ipos + 2] = g_2a2dd0;

    TransformGeom(&pstep->pgeomHull->pxf->matWorld, (GEOMPOINTS *)pstep->pgeomHull->field_0x78, (GEOMPOINTS *)pstep->pgeomHull->field_0x90);
    pstep->ppos = &((GEOMPOINTS *)pstep->pgeomHull->field_0x90)->apos[ipos];
    pstep->pposBumper = &((GEOMPOINTS *)pstep->pgeomHull->field_0x90)->apos[ipos + 1];
    if ((int)(pstep->grfo >> 60) & 1)
        AddSoGeomsToOxa(pstep);
}
