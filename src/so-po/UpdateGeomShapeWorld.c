/* SPDX-License-Identifier: GPL-3.0-or-later */
#include "geom.h"

struct SO;
struct MATRIX4;
struct GEOMSHAPE;
void TransformGeom(const struct MATRIX4 *transform, struct GEOMSHAPE *source, struct GEOMSHAPE *destination);
void MarkSoOxaDirty(struct SO *pso);

void UpdateGeomShapeWorld(struct GEOM *pgeom) {
    struct XF *pxf = pgeom->pxf;
    if (pgeom->generationBound != pxf->generation) {
        TransformGeom(&pxf->matWorld, pgeom->field_0x78, pgeom->field_0x90);
        pgeom->generationBound = pgeom->pxf->generation;
        MarkSoOxaDirty(pgeom->pso);
    }
}
