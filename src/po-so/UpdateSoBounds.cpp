// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
#include "so.h"
#include "oxa.h"
#include "xf.h"
#include "geom.h"
#include "sw.h"
#include "ps2inline.h"
#include "vu0inline.h"

extern "C" {
void UpdateGeomShapeWorld(struct GEOM *pgeom);
void UnqueueSoOxaRecalc(SO *);
extern const QW RO_002A2DE0;
extern const QW RO_002A2DF0;
extern const QW RO_002A2E00;
}
extern SW g_sw;

/* a point through a matrix */
static inline QW TransformPointByMatrix(const QW &v, const MATRIX4 &matrix)
{
    return TransformPoint(v, matrix.row[0], matrix.row[1], matrix.row[2], matrix.row[3]);
}

/* a position moved by the same distance along each axis */
static inline QW OffsetPos(QW pos, float distance)
{
    return ScaleAddX(pos, RO_002A2DE0, VectorHolderFromFloat(distance).m_q);
}

/* the distance between two points */
static inline float SDistance(const QW &posA, const QW &posB)
{
    return LaneXMoved(SqrtX(SquaredLength(VectorSub(posA, posB))));
}

/* the box's low corner lowered to a point */
static inline void ExtendMinimum(QW &minimum, const QW &pos)
{
    minimum = VectorMiniXyz(minimum, pos);
}

/* the box's high corner raised to a point */
static inline void ExtendMaximum(QW &maximum, const QW &pos)
{
    maximum = VectorMaxXyz(maximum, pos);
}

/* the box grown to hold a point */
static inline void ExtendBox(QW &minimum, QW &maximum, QW pos)
{
    ExtendMinimum(minimum, pos);
    ExtendMaximum(maximum, pos);
}

/* Computes the bounding box and the bounding sphere (about the box's centre) of an object from its shapes. */
extern "C" void UpdateSoBounds(SO *pso)
{
    QW minimum = RO_002A2DF0;
    QW maximum = RO_002A2E00;
    GEOM *pgeom;
    int ipos;
    QW pos;
    for (pgeom = (GEOM *)pso->poxa->dlGeom.head; pgeom != 0; pgeom = pgeom->pgeomNext) {
        if (pgeom->loadBits.fHidden)
            continue;
        UpdateGeomShapeWorld(pgeom);
        if (pgeom->grf & GEOM_SPHERE) {
            float radius = pgeom->radius;
            QW *ppos = &pgeom->pxf->matWorld.row[3];
            ExtendMinimum(minimum, OffsetPos(*ppos, -radius));
            ExtendMaximum(maximum, OffsetPos(*ppos, radius));
        } else {
            for (ipos = 0; ipos < pgeom->shapeWorld.cpos; ipos++) {
                ExtendBox(minimum, maximum, pgeom->shapeWorld.apos[ipos]);
            }
        }
        if (pgeom->generationBound != pgeom->generationMat) {
            for (ipos = pgeom->cfixed; ipos < pgeom->shapeWorld.cpos; ipos++) {
                pos = TransformPointByMatrix(pgeom->shapeLocal.apos[ipos], pgeom->matWorld);
                ExtendBox(minimum, maximum, pos);
            }
        }
    }
    *(QW *)pso->poxa->aMin = minimum;
    *(QW *)pso->poxa->aMax = maximum;
    float radiusMax = 0.0f;
    VectorHolder half = VectorHolderFromFloat(0.5f);
    QW center = BlendX(half.m_q, minimum, half.m_q, maximum);
    for (pgeom = (GEOM *)pso->poxa->dlGeom.head; pgeom != 0; pgeom = pgeom->pgeomNext) {
        if (pgeom->grf & GEOM_SPHERE) {
            float radius = SDistance(center, pgeom->pxf->matWorld.row[3]) + pgeom->radius;
            if (radius > radiusMax)
                radiusMax = radius;
        } else {
            for (ipos = 0; ipos < pgeom->shapeWorld.cpos; ipos++) {
                float radius = SDistance(center, pgeom->shapeWorld.apos[ipos]);
                if (radius > radiusMax)
                    radiusMax = radius;
            }
        }
        if (pgeom->generationBound != pgeom->generationMat) {
            for (ipos = pgeom->cfixed; ipos < pgeom->shapeWorld.cpos; ipos++) {
                pos = TransformPointByMatrix(pgeom->shapeLocal.apos[ipos], pgeom->matWorld);
                float radius = SDistance(center, pos);
                if (radius > radiusMax)
                    radiusMax = radius;
            }
        }
    }
    pso->poxa->posCenter = center;
    pso->poxa->sRadius = radiusMax;
    g_sw.fAaoxDirty = 1;
    UnqueueSoOxaRecalc(pso);
}
