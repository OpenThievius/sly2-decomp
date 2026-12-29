// SPDX-License-Identifier: GPL-3.0-or-later
#include "step.h"
#include "goals.h"
#include "vu0inline.h"
#include "ps2inline.h"
extern "C" QW g_2a2dc0;
void BuildStepCrossTriangles(STEP *step, QW (*out)[3]);
extern "C" s32 IntersectRayTriangle(QW direction, QW origin, QW vertex0, QW vertex1, QW vertex2, float *distanceOut, float *barycentricOut);

// steer-ok: retail walks the corners with one pointer; plain QW (or VECTORQW) corners score 34
/* a vector in memory that converts to its quadword */
struct CORNER
{
    QW m_q;
    operator QW() const { return m_q; }
};

/* *presult = the unit vector of *pvector, or the fallback when it is shorter than 0.0001; returns the length */
// steer-ok: retail keeps the vector in a register beside its slot; written out in the body it scores 13
static inline float NormalizeOrFallback(QW *presult, QW *pvector, const QW *pfallback)
{
    QW vector = *pvector;
    QW length = SqrtX(SquaredLength(vector));
    if (LaneXMoved(length) < 0.0001f)
        *presult = *pfallback;
    else
        *presult = ScaleByReciprocalX(vector, length);
    return LaneXMoved(length);
}

/* whether the segment from posStart to posEnd meets one of the two triangles BuildStepCrossTriangles builds under the object; *pposHit = where */
extern "C" int FIntersectStepCross(STEP *step, QW posStart, QW posEnd, QW *pposHit)
{
    CORNER triangles[2][3];
    VECTORQW direction;
    float distance;
    if (step->psoSurface == 0)
        return 0;
    BuildStepCrossTriangles(step, (QW (*)[3])triangles);
    direction.q = VectorSubByReference(posEnd, posStart);
    float length = NormalizeOrFallback(&direction.q, &direction.q, &g_2a2dc0);
    for (unsigned i = 0; i < 2; i++)
    {
        int grf = IntersectRayTriangle(direction.q, posStart, triangles[i][0], triangles[i][1], triangles[i][2], &distance, 0);
        if (distance <= length && (grf & 1))
        {
            VectorHolder scale = VectorHolderFromFloat(distance);
            *pposHit = VectorAdd(posStart, VectorScaleX(direction.q, scale.m_q));
            return 1;
        }
    }
    return 0;
}
