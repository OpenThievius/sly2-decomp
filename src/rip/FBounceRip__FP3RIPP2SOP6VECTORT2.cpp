// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
#include "types.h"
#include "rip.h"
#include "geom.h"
#include "so.h"
#include "clock.h"
#include "goals.h"
#include "ps2inline.h"
#include "vu0inline.h"
#include "vu.h"

#define CLASS_ID_LIQUID_VOLUME 0x59
#define RIPKIND_SPINNING 8

/* RIP kind 8: the bounce's own radius (scaled by RIP::radius's quadratic), restitution and friction */
struct RIPBOUNCE : RIP
{
    /* 0xF0 */ float radiusBounce;
    /* 0xF4 */ float restitution;
    /* 0xF8 */ float friction;
};

extern "C" {
int FIsBasicDerivedFrom(void *, int);
void LoadScaleMatrixVector__FP6VECTORP7MATRIX3T0P7MATRIX4(void *, QW, void *, void *);
void ForceRipFade__FP3RIPf(RIP *, float);
QW VelocityXfAtPos(XF *, void *, QW);
void ClosestPointOnSegment(QW, QW, QW, void *, float *, float *);
extern QW g_2a2da0;
extern QW g_2a2dd0;
extern float g_2c1f60; /* the life left to an effect in a liquid, over which it takes the liquid's velocity */
extern float g_2c1f64; /* how much of the difference to the liquid's velocity it takes at once */
extern float g_2c1f68; /* the least vertical velocity after a bounce */
extern float g_2c1f6c; /* the life left to an effect that fell below it */
}

static inline float GMax(float a, float b) { return a >? b; }

/* the inverse of a solid sphere's moment of inertia for a unit mass: 1 / (2/5 r^2) */
static inline float ReciprocalInertia(float radius)
{
    return 2.5f / (radius * radius);
}

/* the size of the impulse along `direction` at the contact that reverses the approach speed */
static inline float ContactImpulse(QW velocity, QW normal, QW response, float restitution)
{
    return LaneXMoved(DotProduct(velocity, normal)) * (-1.0f - restitution) / LaneXMoved(DotProduct(response, normal));
}

/* the part of a velocity along the surface */
static inline QW TangentPart(QW velocity, QW normal)
{
    return VectorSub(velocity, VectorScaleX(normal, DotProduct(velocity, normal)));
}

static inline QW NormalizeOrFallback(QW vector, QW fallback)
{
    QW length = SqrtX(DotProduct(vector, vector));
    if (LaneXMoved(length) < 0.0001f)
        length = fallback;
    else
        length = ScaleByReciprocalX(vector, length);
    return length;
}

/* base + scale.x * offset */
// steer-ok: base by value is the copy retail makes (vmove $vf11,$vf8) and the arguments put the scale before the offset; ScaleAddX in place scores 99
static inline QW AddScaled(VU_VECTOR base, QW scale, QW offset)
{
    base.m_q = ScaleAddX(base.m_q, offset, scale);
    return base.m_q;
}

/* What an effect does where it runs into a shape. In a liquid volume it takes on the liquid's velocity and fades. Anything else it bounces off as
   a solid sphere: the impulse along the normal and the one with friction are blended so that the least sliding is left, its velocity and spin
   take the result, and it is moved out along the normal. */
extern "C" int FBounceRip__FP3RIPP2SOP6VECTORT2(RIP *effect, GEOM *shape, VU_VECTOR pos, VU_VECTOR normal)
{
    float radius;
    float restitution;
    float friction;
    if (effect->kind == RIPKIND_SPINNING) {
        radius = ((RIPBOUNCE *)effect)->radiusBounce;
        restitution = ((RIPBOUNCE *)effect)->restitution;
        friction = ((RIPBOUNCE *)effect)->friction;
    } else {
        radius = 100.0f;
        restitution = 0.7f;
        friction = 0.8f;
    }
    float lifeFraction = (g_2dded0.t - effect->tStart) / effect->dtLifetime;
    RIPQUADRATIC *sizeCurve = &effect->radius;
    radius *= (sizeCurve->c0 + lifeFraction * (sizeCurve->c1 + lifeFraction * sizeCurve->c2));
    if (FIsBasicDerivedFrom(shape->pso, CLASS_ID_LIQUID_VOLUME)) {
        VECTORQW velocityLiquid;
        LoadScaleMatrixVector__FP6VECTORP7MATRIX3T0P7MATRIX4(shape->pso, pos.m_q, &velocityLiquid, 0);
        effect->field_0x90 = ScaleAddX(effect->field_0x90, VectorSub(velocityLiquid.q, effect->field_0x90), VectorHolderFromMemory(g_2c1f64).m_q); // retail: lw rX,off(rX); qmtc2.ni rX
        effect->field_0xA0 = ScaleByReciprocalX(VectorSub(velocityLiquid.q, effect->field_0x90), VectorHolderFromFloat(g_2c1f60).m_q);
        ForceRipFade__FP3RIPf(effect, g_2c1f60);
        return 1;
    }
    QW arm = VectorScaleX(normal.m_q, VectorHolderFromFloat(-radius).m_q);
    QW angularNormal = CrossProduct(arm, normal.m_q);
    VECTORQW velocitySurface;
    velocitySurface.q = VelocityXfAtPos(shape->pxf, 0, pos.m_q);
    radius = GMax(10.0f, radius);
    QW velocityRelative = VectorSub(VectorAdd(effect->field_0x90, CrossProduct(effect->field_0xD0, arm)), velocitySurface.q);
    QW responseNormal = ScaleAddX(normal.m_q, CrossProduct(angularNormal, arm), VectorHolderFromFloat(ReciprocalInertia(radius)).m_q);
    float impulseNormal = ContactImpulse(velocityRelative, normal.m_q, responseNormal, restitution);
    QW tangents[2]; // retail stores both tangents (0x20($sp), 0x30($sp)) and reads neither
    QW tangentNormal = TangentPart(ScaleAddX(velocityRelative, responseNormal, VectorHolderFromFloat(impulseNormal).m_q), normal.m_q);
    VU_VECTOR normalCopy = normal;
    QW direction = AddScaled(normalCopy, VectorHolderFromFloat(-friction).m_q, NormalizeOrFallback(tangentNormal, g_2a2da0));
    QW angularFriction = CrossProduct(arm, direction);
    QW responseFriction = ScaleAddX(direction, CrossProduct(angularFriction, arm), VectorHolderFromFloat(ReciprocalInertia(radius)).m_q);
    float impulseFriction = ContactImpulse(velocityRelative, normal.m_q, responseFriction, restitution);
    QW tangentFriction = TangentPart(ScaleAddX(velocityRelative, responseFriction, VectorHolderFromFloat(impulseFriction).m_q), normal.m_q);
    tangents[0] = tangentNormal;
    tangents[1] = tangentFriction;
    float blend;
    float distance;
    ClosestPointOnSegment(g_2a2dd0, tangentNormal, tangentFriction, 0, &blend, &distance);
    effect->field_0x90 = VectorAdd(effect->field_0x90, BlendX(VectorHolderFromFloat((1.0f - blend) * impulseNormal).m_q, normal.m_q, VectorHolderFromFloat(blend * impulseFriction).m_q, direction));
    effect->field_0xD0 = ScaleAddX(effect->field_0xD0, BlendX(VectorHolderFromFloat((1.0f - blend) * impulseNormal).m_q, angularNormal, VectorHolderFromFloat(blend * impulseFriction).m_q, angularFriction), VectorHolderFromFloat(ReciprocalInertia(radius)).m_q);
    if (((VECTOR *)&effect->field_0x90)->z < g_2c1f68) {
        ((VECTOR *)&effect->field_0x90)->z = g_2c1f68;
        ForceRipFade__FP3RIPf(effect, g_2c1f6c);
    }
    float depth = LaneX(GeneralFromVector(DotProduct(VectorSub(pos.m_q, effect->pos), normal.m_q)));
    effect->pos = ScaleAddX(effect->pos, normal.m_q, VectorHolderFromFloat(GMax(depth, 0.0f) + 1.0f).m_q);
    return 1;
}
