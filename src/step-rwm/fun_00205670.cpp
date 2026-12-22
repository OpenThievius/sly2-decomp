// SPDX-License-Identifier: GPL-3.0-or-later
#include "step.h"
#include "goals.h"
#include "vu0inline.h"
#include "ps2inline.h"
extern "C" QW g_2a2dc0;
void func_002057E8(STEP *step, QW (*out)[3]);
extern "C" int FIntersectRayTriangle(QW direction, QW origin, QW corner0, QW corner1, QW corner2, float *pdistance, int fBackface);

// steer-ok: retail walks the corners with one pointer; plain QW (or VECTORQW) corners score 34
/* a vector in memory that converts to its quadword (as VEC in src/sw/FreeSwMqList_file.cpp, without its constructor) */
struct VEC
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

/* whether the segment from posStart to posEnd meets one of the two triangles func_002057E8 builds under the object; *pposHit = where */
extern "C" int func_00205670(STEP *step, QW posStart, QW posEnd, QW *pposHit)
{
    VEC triangles[2][3];
    VECTORQW direction;
    float distance;
    if (step->psoSurface == 0)
        return 0;
    func_002057E8(step, (QW (*)[3])triangles);
    direction.q = VectorSubByReference(posEnd, posStart);
    float length = NormalizeOrFallback(&direction.q, &direction.q, &g_2a2dc0);
    for (unsigned i = 0; i < 2; i++)
    {
        int grf = FIntersectRayTriangle(direction.q, posStart, triangles[i][0], triangles[i][1], triangles[i][2], &distance, 0);
        if (distance <= length && (grf & 1))
        {
            VectorHolder scale = VectorHolderFromFloat(distance);
            *pposHit = VectorAdd(posStart, VectorScaleX(direction.q, scale.m_q));
            return 1;
        }
    }
    return 0;
}
