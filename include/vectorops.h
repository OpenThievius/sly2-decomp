/* SPDX-License-Identifier: GPL-3.0-or-later */
/* Vector operations that return a value: one real operation on quadwords held in a VectorHolder (include/vu0inline.h), as a vector class of
   the original would have them, so the result is a small struct with a stack home. Built on the helpers of vu0inline.h, no asm of their own.
   Ruled 2026-12-23 (docs/contributing/exceptions.md "Value-returning vector operations"): shared here, never copied into a source. C++ only. */
#ifndef SLY2_VECTOROPS_H
#define SLY2_VECTOROPS_H
#include "types.h"
#include "sly2.h"
#include "ps2inline.h"
#include "vu0inline.h"
#ifdef __cplusplus

/* a quadword as a vector value: a plain copy */
static inline VectorHolder HolderOf(QW quad)
{
    VectorHolder holder;
    holder.m_q = quad;
    return holder;
}

/* first + second; the operands are read where they live */
static inline VectorHolder SumHolder(const QW &first, const QW &second)
{
    VectorHolder sum;
    sum.m_q = VectorAdd(first, second);
    return sum;
}

/* first - second */
static inline VectorHolder DifferenceHolder(QW first, QW second)
{
    VectorHolder difference;
    difference.m_q = VectorSub(first, second);
    return difference;
}

/* the way from one position to another */
static inline VectorHolder DisplacementHolder(QW posFrom, QW posTo)
{
    VectorHolder displacement;
    displacement.m_q = VectorSub(posTo, posFrom);
    return displacement;
}

/* vector * lane x of scale */
static inline VectorHolder ScaleHolder(QW vector, QW scale)
{
    VectorHolder scaled;
    scaled.m_q = VectorScaleX(vector, scale);
    return scaled;
}

/* start + step * lane x of scale */
static inline VectorHolder ScaleAddHolder(QW start, QW step, QW scale)
{
    VectorHolder sum;
    sum.m_q = ScaleAddX(start, step, scale);
    return sum;
}

/* the point `distance` along `direction` from `origin` */
static inline VectorHolder PointAlongHolder(QW origin, QW direction, float distance)
{
    VectorHolder point;
    point.m_q = ScaleAddX(origin, direction, VectorHolderFromFloat(distance).m_q);
    return point;
}

/* a point through a matrix */
static inline VectorHolder TransformPointHolder(QW point, const MATRIX4 &matrix)
{
    VectorHolder holder;
    holder.m_q = TransformPoint(point, matrix.row[0], matrix.row[1], matrix.row[2], matrix.row[3]);
    return holder;
}

/* the same operations on vector values */
static inline VectorHolder operator-(VectorHolder first, VectorHolder second) { return HolderOf(VectorSub(first.m_q, second.m_q)); }
static inline VectorHolder Dot(VectorHolder first, VectorHolder second) { return HolderOf(DotProduct(first.m_q, second.m_q)); }
static inline VectorHolder Cross(VectorHolder first, VectorHolder second) { return HolderOf(CrossProduct(first.m_q, second.m_q)); }
static inline VectorHolder Root(VectorHolder value) { return HolderOf(SqrtX(value.m_q)); }
static inline VectorHolder Over(VectorHolder value, VectorHolder divisor) { return HolderOf(ScaleByReciprocalX(value.m_q, divisor.m_q)); }
static inline VectorHolder AddScaled(VectorHolder base, VectorHolder direction, VectorHolder scale)
{
    return HolderOf(ScaleAddX(base.m_q, direction.m_q, scale.m_q));
}
static inline VectorHolder Blend(VectorHolder firstScale, VectorHolder first, VectorHolder secondScale, VectorHolder second)
{
    return HolderOf(BlendX(firstScale.m_q, first.m_q, secondScale.m_q, second.m_q));
}
static inline VectorHolder Length(VectorHolder value) { return Root(Dot(value, value)); }

/* the unit vector along `value`, with no guard against a zero length */
static inline VectorHolder UnitHolder(VectorHolder value) { return Over(value, Length(value)); }

/* scales `vector` to unit length into *presult, or stores `fallback` when it is shorter than 0.0001; returns the length it had */
static inline float NormalizeHolder(VectorHolder vector, QW *presult, const QW &fallback)
{
    VectorHolder length = Length(vector);
    if (LaneXMoved(length.m_q) < 0.0001f)
        *presult = fallback;
    else
        *presult = Over(vector, length).m_q;
    return LaneXMoved(length.m_q);
}

/* the unit vector along `vector`, or `fallback` when it is shorter than 0.0001 */
static inline QW UnitVectorOr(QW vector, QW fallback)
{
    QW length = SqrtX(SquaredLength(vector));
    if (LaneXMoved(length) < 0.0001f)
        return fallback;
    return ScaleByReciprocalX(vector, length);
}

/* UnitVectorOr as a vector value */
static inline VectorHolder UnitHolderOr(QW vector, QW fallback)
{
    QW length = SqrtX(SquaredLength(vector));
    if (LaneXMoved(length) < 0.0001f)
        return HolderOf(fallback);
    return HolderOf(ScaleByReciprocalX(vector, length));
}

/* the unit vector along `vector`, with no guard against a zero length */
static inline QW Normalize(QW vector)
{
    return ScaleByReciprocalX(vector, SqrtX(DotProduct(vector, vector)));
}

/* a point through a matrix */
static inline QW TransformPointByMatrix(QW point, const MATRIX4 &matrix)
{
    return TransformPoint(point, matrix.row[0], matrix.row[1], matrix.row[2], matrix.row[3]);
}

/* a vector in memory, 16-byte aligned: its lanes by index, or whole, moved to and from a vector register */
struct VECTORMEM {
    float ag[4];
    VECTORMEM &operator=(QW quad)
    {
        *(QW *)this = quad;
        return *this;
    }
    operator QW() const { return *(const QW *)this; }
} __attribute__((aligned(16)));

/* a float in lane x of a VU register, for the vmulx family: kept as a vector in memory as well */
static inline QW ScaleFromFloat(float value)
{
    VECTORMEM scale;
    scale = VectorFromFloat(value);
    return scale;
}

#endif
#endif
