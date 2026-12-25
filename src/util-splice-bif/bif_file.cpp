// SPDX-License-Identifier: GPL-3.0-or-later
// Retail 0X11E198-0X11F440: one source file, its end from the constructor list (config/us/whole_files.tsv).
// Vector geometry (polar and spherical offsets, angles, projections, closest points, smoothing), then the static initializer that creates the
// script values' slot heaps.
#include "splicesizes.h"
#include "m2c_macros.h"
#include "include_asm.h"
#include "vu0inline.h"
#include "ps2inline.h"
#include "sly2.h"
#include "types.h"
#include "slotso.h"
#include "vectorops.h"

INCLUDE_ASM(0X11E198);

void CalculateSinCos__FfPfT1(float angle, float *sine, float *cosine);
extern "C" {
float acosf(float);
float atan2f(float, float);
float RadNormalize__Ff(float);
float GSmooth__FfffP3SMPPf(float current, float goal, float dt, SMP *smoothing, float *speedOut);
extern QW g_2a2da0; /* the unit x vector */
extern QW g_2a2dc0; /* the unit z vector */
extern QW g_2a2dd0; /* the zero vector */
}

#define NEARLY_ZERO_LENGTH 0.0001f

/* the vector at `angle` in the xy plane, `radius` long there, with height `height`; retail returns it and never reads its first argument */
extern "C" QW SetVectorCylind__FP6VECTORfff(void *unused, float angle, float radius, float height)
{
    struct { QW vector; float sine; float cosine; } locals;
    CalculateSinCos__FfPfT1(angle, &locals.sine, &locals.cosine);
    float x = locals.cosine * radius;
    locals.vector = VectorFromFloats3(x, locals.sine * radius, height);
    return locals.vector;
}

/* the vector `length` long at angle `pan` in the xy plane and `tilt` above it; retail returns it and never reads its first argument */
extern "C" QW SetVectorSphere__FP6VECTORfff(void *unused, float pan, float tilt, float length)
{
    struct { QW vector; float panSine; float panCosine; float tiltSine; float tiltCosine; } locals;
    CalculateSinCos__FfPfT1(pan, &locals.panSine, &locals.panCosine);
    CalculateSinCos__FfPfT1(tilt, &locals.tiltSine, &locals.tiltCosine);
    locals.vector = VectorFromFloats3(locals.tiltCosine * locals.panCosine * length, locals.tiltCosine * locals.panSine * length, locals.tiltSine * length);
    return locals.vector;
}

/* Splits a vector into its part along the unit vector `axis` and the rest, and returns its length along the axis. Both outputs are optional. */
extern "C" float SProjectVector__FP6VECTORT0(QW vector, QW axis, QW *alongOut, QW *acrossOut)
{
    QW dot = DotProduct(vector, axis);
    VectorHolder along;
    along = ScaleHolder(axis, dot);
    if (alongOut != 0)
        *alongOut = along.m_q;
    if (acrossOut != 0)
        *acrossOut = VectorSub(vector, along.m_q);
    return LaneX(dot);
}

static inline QW NormalizeVector(QW vector)
{
    return ScaleByReciprocalX(vector, SqrtX(DotProduct(vector, vector)));
}

/* two unit vectors at right angles to `normal` and to each other: normals[0] is reference x normal (alternateReference x normal when the
   reference is almost parallel to the normal), normals[1] is normal x normals[0] */
extern "C" void GetNormalVectors__FP6VECTORN30(QW normal, QW reference, QW alternateReference, QW *normals)
{
    QW side = CrossProduct(reference, normal);
    if (LaneXMoved(DotProduct(side, side)) < NEARLY_ZERO_LENGTH)
        side = CrossProduct(alternateReference, normal);
    QW up = CrossProduct(normal, side);
    normals[0] = NormalizeVector(side);
    normals[1] = NormalizeVector(up);
}

/* (x, y, z) as a quadword, also written to `vector` */
static inline QW SetVector(VECTOR *vector, float x, float y, float z)
{
    QW packed = VectorFromFloats3(x, y, z);
    *(QW *)vector = packed;
    return packed;
}

/* a unit vector perpendicular to `vec`: the cross product of `vec` with the vector that swaps its two larger components (one negated) and
   leaves the smallest out, normalized */
extern "C" QW GetPerpendicularVector(QW vec)
{
    VECTOR swapped;
    QW other;
    float absoluteX = __builtin_fabsf(LaneX(vec));
    float absoluteY = __builtin_fabsf(LaneYInGeneralRegister(vec));
    float absoluteZ = __builtin_fabsf(LaneZInGeneralRegister(vec));
    if (absoluteX <= absoluteY) {
        if (absoluteX <= absoluteZ)
            other = SetVector(&swapped, 0.0f, LaneZInGeneralRegister(vec), -LaneYInGeneralRegister(vec));
        else
            other = SetVector(&swapped, LaneYInGeneralRegister(vec), -LaneX(vec), 0.0f);
    } else if (absoluteY <= absoluteZ) {
        other = SetVector(&swapped, LaneZInGeneralRegister(vec), 0.0f, -LaneX(vec));
    } else {
        other = SetVector(&swapped, LaneYInGeneralRegister(vec), -LaneX(vec), 0.0f);
    }
    QW cross = CrossProduct(vec, other);
    return ScaleByReciprocalX(cross, SqrtX(DotProduct(cross, cross)));
}

/* The angle between two vectors in radians, 0 when either is almost zero. `normal`, optional, gets the unit vector the first turns about to reach
   the second. */
extern "C" float RadBetweenVectors__FP6VECTORN20(QW a, QW b, QW *normal)
{
    float lengthA = LaneX(SqrtX(SquaredLength(a)));
    float lengthB = LaneX(SqrtX(SquaredLength(b)));
    if (lengthA < NEARLY_ZERO_LENGTH || lengthB < NEARLY_ZERO_LENGTH) {
        if (normal)
            *normal = g_2a2da0;
        return 0.0f;
    }
    if (normal) {
        QW cross = CrossProduct(a, b);
        float length = LaneXInGeneralRegister(SqrtX(SquaredLength(cross)));
        if (length > 1e-8f)
            cross = ScaleByReciprocalX(cross, VectorHolderFromFloat(length).m_q);
        else
            cross = GetPerpendicularVector(a);
        *normal = cross;
    }
    return acosf(LaneXMoved(DotProduct(a, b)) / (lengthA * lengthB));
}

/* The closest points of the lines posA0-posA1 and posB0-posB1: parameters gets the fraction along each line (0 when the lines are almost
   parallel), *normalOut the unit vector from the first line to the second and *distanceOut the distance along it */
extern "C" void FindClosestPointBetweenLines__FP6VECTORN30PfT4T0(QW posA0, QW posA1, QW posB0, QW posB1, float *parameters, float *distanceOut, QW *normalOut)
{
    QW directionA = VectorSub(posA1, posA0);
    QW directionB = VectorSub(posB1, posB0);
    QW between = VectorSub(posB0, posA0);
    QW normal = CrossProduct(directionA, directionB);
    float lengthSquared = LaneXMoved(DotProduct(normal, normal));
    if (lengthSquared < NEARLY_ZERO_LENGTH) {
        normal = between;
        parameters[0] = parameters[1] = 0.0f;
    } else {
        parameters[0] = LaneXMoved(DotProduct(CrossProduct(between, directionB), normal)) / lengthSquared;
        parameters[1] = LaneXMoved(DotProduct(CrossProduct(between, directionA), normal)) / lengthSquared;
        if (LaneXMoved(DotProduct(between, normal)) < 0.0f)
            normal = VectorScaleX(normal, VectorHolderFromFloat(-1.0f).m_q);
    }
    QW fallback = g_2a2dc0;
    QW length = SqrtX(DotProduct(normal, normal));
    if (LaneXMoved(length) < NEARLY_ZERO_LENGTH)
        length = fallback;
    else
        length = ScaleByReciprocalX(normal, length);
    normal = length;
    StoreLaneXWordMoved(distanceOut, DotProduct(normal, between));
    *normalOut = normal;
}

static inline float LimitFloat(float value, float minimum, float maximum)
{
    if (value < minimum)
        return minimum;
    if (maximum < value)
        return maximum;
    return value;
}

/* *vector becomes a unit vector, or the fallback when it is shorter than 0.0001; returns its length in lane x */
static inline QW NormalizeOrFallback(QW *vector, const QW *fallback)
{
    QW length = SqrtX(DotProduct(*vector, *vector));
    if (LaneXMoved(length) < NEARLY_ZERO_LENGTH)
        *vector = *fallback;
    else
        *vector = ScaleByReciprocalX(*vector, length);
    return length;
}

/* FindClosestPointBetweenLines for two segments: both parameters are clamped to 0..1, *normalOut is the unit vector from the point on the
   first segment to the point on the second (g_2a2da0 when they meet) and *distanceOut the distance between them */
extern "C" void FindClosestPointBetweenLineSegments__FP6VECTORN40PfT0(QW posA0, QW posA1, QW posB0, QW posB1, float *parameters, float *distanceOut, QW *normalOut)
{
    FindClosestPointBetweenLines__FP6VECTORN30PfT4T0(posA0, posA1, posB0, posB1, parameters, distanceOut, normalOut);
    parameters[0] = LimitFloat(parameters[0], 0.0f, 1.0f);
    parameters[1] = LimitFloat(parameters[1], 0.0f, 1.0f);
    *normalOut = BlendFourX(VectorHolderFromFloat(parameters[0] - 1.0f).m_q, posA0, VectorHolderFromFloat(-parameters[0]).m_q, posA1,
                          VectorHolderFromFloat(1.0f - parameters[1]).m_q, posB0, VectorHolderFromFloat(parameters[1]).m_q, posB1);
    QW length = NormalizeOrFallback(normalOut, &g_2a2da0);
    *(u32 *)distanceOut = VectorWordX(length);
}

/* A vector's angle in the xy plane and its elevation above it, in radians. Both outputs are optional. */
extern "C" void CalculateVectorPanTilt__FP6VECTORPfT1(QW vec, float *pan, float *tilt)
{
    if (pan) {
        *pan = RadNormalize__Ff(atan2f(LaneYInGeneralRegister(vec), LaneX(vec)));
    }
    if (tilt) {
        float y = LaneYInGeneralRegister(vec);
        float x = LaneX(vec);
        float z = LaneZInGeneralRegister(vec);
        *tilt = RadNormalize__Ff(atan2f(z, Sqrt(x * x + y * y)));
    }
}

/* The vector, scaled down to the length `limit` when it is longer. */
extern "C" QW LimitVectorLength__FP6VECTORfT0(QW vector, float limit)
{
    float length = LaneX(SqrtX(SquaredLength(vector)));
    if (limit < length)
        return VectorScaleX(vector, VectorHolderFromFloat(limit / length).m_q);
    return vector;
}

/* Finds where the lines posA0-posA1 and posB0-posB1 pass closest to each other: parameters gets the fraction along each line, normalOut the
   unit common normal pointing from the first line to the second. Returns 0 when the lines are parallel. Both outputs are optional. */
extern "C" int func_0011EA60(QW posA0, QW posA1, QW posB0, QW posB1, float *parameters, QW *normalOut)
{
    QW offset = VectorSub(posB0, posA0);
    QW directionA = VectorSub(posA1, posA0);
    QW directionB = VectorSub(posB1, posB0);
    QW cross = CrossProduct(directionA, directionB);
    QW toB = VectorCopy(offset);
    QW normal = VectorCopy(cross);
    QW crossB = CrossProduct(toB, directionB);
    float normalSquared = LaneXMoved(SquaredLength(normal));
    QW crossA = CrossProduct(toB, directionA);
    if (normalSquared < 1e-6f)
        return 0;
    // steer-ok: each output guarded on its own; both under one guard scores 35 (register allocation), retail tests parameters once
    if (parameters)
        parameters[0] = LaneXMoved(DotProduct(crossB, normal)) / normalSquared;
    if (parameters)
        parameters[1] = LaneXMoved(DotProduct(crossA, normal)) / normalSquared;
    float sign = LaneXMoved(DotProduct(offset, normal)) < 0.0f ? -1.0f : 1.0f;
    if (normalOut)
        *normalOut = VectorScaleX(cross, VectorHolderFromFloat(sign / Sqrt(normalSquared)).m_q);
    return 1;
}

INCLUDE_ASM(0X11EBA0);

/* Whether a ray hits a triangle: *distanceOut gets how far along `direction`, barycentricOut the hit's weights of vertex1 and vertex2. Both outputs
   are optional. A ray almost parallel to the triangle misses it. */
extern "C" s32 FIntersectRayTriangle(QW direction, QW origin, QW vertex0, QW vertex1, QW vertex2, float *distanceOut, float *barycentricOut)
{
    VECTOR edge1, edge2, perpendicular, fromVertex, fromVertexCross;
    *(QW *)&edge1 = VectorSub(vertex1, vertex0);
    *(QW *)&edge2 = VectorSub(vertex2, vertex0);
    *(QW *)&perpendicular = CrossProduct(direction, *(QW *)&edge2);
    float determinant = LaneXMoved(DotProduct(*(QW *)&edge1, *(QW *)&perpendicular));
    if (-1e-6f < determinant && determinant < 1e-6f)
    {
        return 0;
    }
    float inverseDeterminant = 1.0f / determinant;
    *(QW *)&fromVertex = VectorSub(origin, vertex0);
    float u = LaneXMoved(DotProduct(*(QW *)&fromVertex, *(QW *)&perpendicular)) * inverseDeterminant;
    if (u < 0.0f || 1.0f < u)
    {
        return 0;
    }
    *(QW *)&fromVertexCross = CrossProduct(*(QW *)&fromVertex, *(QW *)&edge1);
    float v = LaneXMoved(DotProduct(direction, *(QW *)&fromVertexCross)) * inverseDeterminant;
    if (v < 0.0f || 1.0f < u + v)
    {
        return 0;
    }
    float distance = LaneXMoved(DotProduct(*(QW *)&edge2, *(QW *)&fromVertexCross)) * inverseDeterminant;
    if (distance < 0.0f)
    {
        return 0;
    }
    if (distanceOut != 0)
    {
        *distanceOut = distance;
    }
    if (barycentricOut != 0)
    {
        barycentricOut[0] = u;
        barycentricOut[1] = v;
    }
    return 1;
}

INCLUDE_ASM(0X11ED38);

/* The point closest to `pos` on the line lineStart-lineEnd: its fraction along lineStart to lineEnd and its distance from `pos`. Every output is
   optional. */
extern "C" void ClosestPointOnLine(QW pos, QW lineStart, QW lineEnd, QW *closestOut, float *parameterOut, float *distanceOut)
{
    VectorHolder edge;
    edge = DifferenceHolder(lineEnd, lineStart);
    QW offset = VectorSub(pos, lineStart);
    float numerator = LaneXMoved(DotProduct(offset, edge.m_q));
    float denominator = LaneXMoved(SquaredLength(edge.m_q));
    float u = numerator / denominator;
    if (parameterOut != 0)
        *parameterOut = u;
    if (closestOut != 0 || distanceOut != 0) {
        VectorHolder closest;
        closest = ScaleAddHolder(lineStart, edge.m_q, VectorHolderFromFloat(u).m_q);
        if (closestOut != 0)
            *closestOut = closest.m_q;
        if (distanceOut != 0)
            StoreLaneXWord(distanceOut, SqrtX(SquaredLength(VectorSub(pos, closest.m_q))));
    }
}

/* The point closest to `pos` on the segment lineStart-lineEnd: its fraction along the segment, clamped to 0..1, and its distance from `pos`. Every
   output is optional. */
extern "C" void ClosestPointOnSegment(QW pos, QW lineStart, QW lineEnd, QW *closestOut, float *parameterOut, float *distanceOut)
{
    QW edge = VectorSub(lineEnd, lineStart);
    QW offset = VectorSub(pos, lineStart);
    QW squares = SquaredLength(edge);
    QW products = DotProduct(offset, edge);
    float numerator = LaneXMoved(products);
    float denominator = LaneXMoved(squares);
    float u = numerator / denominator;
    u = LimitFloat(u, 0.0f, 1.0f);
    if (parameterOut != 0)
        *parameterOut = u;
    if (closestOut != 0 || distanceOut != 0) {
        VectorHolder closest;
        closest = ScaleAddHolder(lineStart, edge, VectorHolderFromFloat(u).m_q);
        if (closestOut != 0)
            *closestOut = closest.m_q;
        if (distanceOut != 0)
            StoreLaneXWord(distanceOut, SqrtX(SquaredLength(VectorSub(pos, closest.m_q))));
    }
}

INCLUDE_ASM(0X11EF00);

/* Splits a vector into cylindrical coordinates: the angle in the xy plane, the length in that plane and the height. Each output is optional. */
extern "C" void DecomposeCylind(QW vec, float *panOut, float *radiusOut, float *heightOut)
{
    if (panOut) {
        *panOut = RadNormalize__Ff(atan2f(LaneYInGeneralRegister(vec), LaneX(vec)));
    }
    if (radiusOut) {
        *(u32 *)radiusOut = VectorWordX(SqrtX(SquaredLengthXy(vec)));
    }
    if (heightOut) {
        *heightOut = LaneZ(vec);
    }
}

/* Splits a vector into spherical coordinates: the angle in the xy plane, the elevation above it and the length. Each output is optional. */
extern "C" void DecomposeSphere(QW vec, float *panOut, float *tiltOut, float *lengthOut)
{
    if (panOut) {
        *panOut = RadNormalize__Ff(atan2f(LaneYInGeneralRegister(vec), LaneXMoved(vec)));
    }
    if (tiltOut) {
        *tiltOut = RadNormalize__Ff(atan2f(LaneZInGeneralRegister(vec), LaneXMoved(SqrtX(SquaredLengthXy(vec)))));
    }
    if (lengthOut) {
        StoreLaneXWord(lengthOut, SqrtX(SquaredLength(vec)));
    }
}

static inline VectorHolder DisplacementBetween(QW posFrom, QW posTo)
{
    VectorHolder displacement;
    displacement.m_q = VectorSub(posTo, posFrom);
    return displacement;
}

/* Moves `current` towards `goal` over dt seconds, the distance eased by GSmooth. `velocityOut`, optional, gets the velocity. */
extern "C" QW PosSmooth(float dt, QW current, QW goal, SMP *smoothing, QW *velocityOut)
{
    VectorHolder displacement;
    displacement = DisplacementBetween(current, goal);
    float distance = LaneX(SqrtX(DotProduct(displacement.m_q, displacement.m_q)));
    if (NEARLY_ZERO_LENGTH < distance) {
        float speed;
        float distanceSmoothed = GSmooth__FfffP3SMPPf(0.0f, distance, dt, smoothing, &speed);
        if (velocityOut)
            *velocityOut = VectorScaleX(displacement.m_q, VectorHolderFromFloat(speed / distance).m_q);
        return ScaleAddX(current, displacement.m_q, VectorHolderFromFloat(distanceSmoothed / distance).m_q);
    }
    if (velocityOut)
        *velocityOut = g_2a2dd0;
    return goal;
}

/* The cosine of the angle between two vectors in lane x, 0 when either is shorter than 0.0001. */
extern "C" QW GCosAngle(QW vecA, QW vecB)
{
    float lengthA = LaneX(SqrtX(SquaredLength(vecA)));
    if (lengthA < NEARLY_ZERO_LENGTH)
        return VectorHolderMoveFloat(0.0f).m_q;
    float lengthB = LaneX(SqrtX(SquaredLength(vecB)));
    if (lengthB < NEARLY_ZERO_LENGTH)
        return VectorHolderMoveFloat(0.0f).m_q;
    return VectorHolderMoveFloat(LaneXMoved(DotProduct(vecA, vecB)) / (lengthA * lengthB)).m_q;
}

INCLUDE_ASM(0X11F278);

extern QW RO_002A2DF0;

/* The smallest x, y and z among `count` vertices; the largest float in each when there are none. */
extern "C" QW VecMinOfVerts(int count, QW *verts) {
    QW minimum = RO_002A2DF0;
    if (count > 0) {
        do {
            minimum = VectorMiniXyz(*verts, minimum);
            count -= 1;
            verts++;
        } while (count != 0);
    }
    return minimum;
}

extern QW RO_002A2E00;

/* The largest x, y and z among `count` vertices; the lowest float in each when there are none. */
extern "C" QW VecMaxOfVerts(int count, QW *verts) {
    QW maximum = RO_002A2E00;
    if (count > 0) {
        do {
            maximum = VectorMaxXyz(*verts, maximum);
            count -= 1;
            verts++;
        } while (count != 0);
    }
    return maximum;
}

s32 CreateSlotheapSwAlign(s32 *slotheap, s32 slotSize, s32 slotsPerBlock, s32 alignment);

/* how many modules' static initializers have run for each heap below: the first one creates it */
extern s32 B_002DD2E0;
extern s32 B_002DD2E4;
extern s32 B_002DD2E8;
extern s32 B_002DD2EC;
extern s32 B_002DD2F0;
extern s32 B_002DD2F4;

/* the slot heaps of the script values' nodes (splicenodes.h): pairs, varbs, frames, procedures, sidebags and methods */
extern s32 B_004520A8;
extern s32 B_004520D0;
extern s32 B_004520F8;
extern s32 B_00452120;
extern s32 B_00452148;
extern s32 B_00452170;

#define STATIC_INITIALIZATION_PRIORITY 0xFFFF
#define SLOT_ALIGNMENT 0x10

void bif__static_initialization_and_destruction_0(s32 isInitializing, s32 priority) {
    if ((priority == STATIC_INITIALIZATION_PRIORITY) && (isInitializing != 0)) {
        if (++B_002DD2E0 == 1) {
            CreateSlotheapSwAlign(&B_004520A8, PAIR_SIZE, 0x2000, SLOT_ALIGNMENT);
        }
        if (++B_002DD2E4 == 1) {
            CreateSlotheapSwAlign(&B_004520D0, VARB_SIZE, 0x800, SLOT_ALIGNMENT);
        }
        if (++B_002DD2E8 == 1) {
            CreateSlotheapSwAlign(&B_004520F8, FRAME_SIZE, 0x200, SLOT_ALIGNMENT);
        }
        if (++B_002DD2EC == 1) {
            CreateSlotheapSwAlign(&B_00452120, PROC_SIZE, 0x800, SLOT_ALIGNMENT);
        }
        if (++B_002DD2F0 == 1) {
            CreateSlotheapSwAlign(&B_00452148, SIDEBAG_SIZE, 0xC8, SLOT_ALIGNMENT);
        }
        if (++B_002DD2F4 == 1) {
            CreateSlotheapSwAlign(&B_00452170, METHOD_SIZE, 0x100, SLOT_ALIGNMENT);
        }
    }
}

void bif__GLOBAL__I_slotheaps(void) {
    bif__static_initialization_and_destruction_0(1, STATIC_INITIALIZATION_PRIORITY);
}
