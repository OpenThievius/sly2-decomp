// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
#include "lsg.h"
#include "ps2inline.h"
#include "vu0inline.h"
extern "C" {
extern QW g_2a2da0;
void InitPlaneFromNormalPos(QW *plane, QW normal, QW pos);
}

/* *presult = the unit vector of `vector`, or the fallback when it is shorter than 0.0001 */
static inline void NormalizeOrFallback(QW *presult, QW vector, QW fallback)
{
    QW length = SqrtX(SquaredLength(vector));
    if (LaneXMoved(length) < 0.0001f)
        *presult = fallback;
    else
        *presult = ScaleByReciprocalX(vector, length);
}

#ifdef __mips__
static inline float GMin(float a, float b) { return a <? b; }
static inline float GMax(float a, float b) { return a >? b; }
#else
static inline float GMin(float a, float b) { return a < b ? a : b; } /* host: GCC 2.95 has no <? and >? on clang */
static inline float GMax(float a, float b) { return a > b ? a : b; }
#endif

/* Clips the edge from a to b to the sphere around `center`: fills the first LSG of `out` with the parameters, points and tangent planes of
   the two crossings. Returns the number of segments, 1 or 0 */
extern "C" int ClsgClipEdgeToSphere__FP6VECTORfT0T0iP3LSG(QW center, float radius, QW a, QW b, int clsgMax, LSG *out)
{
    if (clsgMax <= 0)
        return 0;
    float au[2];
    QW offset = VectorSub(a, center);
    float cc = LaneXMoved(SquaredLength(offset)) - radius * radius;
    QW edge = VectorSub(b, a);
    float aa;
    float bb = 2.0f * LaneXMoved(DotProduct(edge, offset));
    aa = LaneXMoved(SquaredLength(edge));
    float discriminant = bb * bb - 4.0f * aa * cc;
    if (discriminant < 0.0001f)
        return 0;
    discriminant = Sqrt(discriminant);
    float uEnter = (-bb - discriminant) / (aa + aa);
    float uExit = (-bb + discriminant) / (aa + aa);
    au[0] = uEnter;
    au[1] = uExit;
    if (uEnter < 0.0f && uExit < 0.0f)
        return 0;
    if (uEnter > 1.0f && uExit > 1.0f)
        return 0;
    uEnter = GMax(0.0f, au[0]);
    uExit = GMin(1.0f, au[1]);
    au[0] = uEnter;
    au[1] = uExit;
    for (int i = 0; i < 2; i++) {
        float u = au[i];
        out->as[i] = u;
        QW scaleB = VectorHolderFromFloat(u).m_q;
        QW scaleA = VectorHolderFromFloat(1.0f - u).m_q;
        QW pos = BlendX(scaleB, b, scaleA, a);
        out->apos[i] = pos;
        QW normal;
        NormalizeOrFallback(&normal, VectorSubByReference(pos, center), g_2a2da0);
        InitPlaneFromNormalPos(&out->anormal[i], normal, pos);
    }
    out->unk48 = 1;
    return 1;
}
